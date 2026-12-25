/* sieveA.c -- Erdos #388, program A.
   Finds all x in [Xlo,Xhi] such that P_k1(x)=x(x+1)...(x+k1-1) is, modulo every
   prime q of a fixed list, congruent to some value P_k2(s) (s mod q).
   Any x with P_k1(x)=P_k2(y) for an integer y survives (necessary condition).
   Method: wheel over the first `nwheel` informative primes (CRT enumeration of
   allowed residues r mod M1), then for each progression x=r+M1*t a bit sieve
   over t, 64 values of t per machine word, with the next `nsieve` primes.
   Usage: sieveA k1 k2 Xlo Xhi nwheel nsieve [G [GS]]  (nsieve counts primes)
   Output: one line "S x" per survivor; final line "END progs=.. tcount=.. surv=..".
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
#define MAXP 400
static int k1,k2; static u64 Xlo,Xhi;
static int nq, Q[MAXP]; static unsigned char *al[MAXP];
static int nwheel,nsieve,G,GS=1,lastp=0;
static u64 M1;
static int wq[32], wn[32]; static u64 *wterm[32];      /* wheel prime, #allowed, term r*e mod M1 */
static int sq[MAXP]; static u64 *win[MAXP]; static u64 sinv[MAXP]; /* sieve primes */
static uint32_t *wph[32];  /* wph[i][idx*G+g] = phase contribution for front prime g */
static u64 progs=0,tcount=0,surv=0;

static u64 pmod(u64 x,int k,u64 q){u64 r=1;for(int i=0;i<k;i++) r=r*((x+i)%q)%q;return r;}
static u64 inv(u64 a,u64 m){ /* a^{-1} mod m (extended Euclid), gcd(a,m)=1 */
  long long t=0,nt=1; long long r=(long long)m,nr=(long long)(a%m);
  while(nr){ long long qq=r/nr; long long x=t-qq*nt; t=nt; nt=x; x=r-qq*nr; r=nr; nr=x; }
  if(r!=1){fprintf(stderr,"no inverse\n");exit(1);} if(t<0) t+=(long long)m; return (u64)t; }

static void leaf(u64 r,const uint32_t *ph){
  if(r>Xhi) return;
  u64 tlo = (r>=Xlo)?0:(Xlo-r+M1-1)/M1;
  u64 thi = (Xhi-r)/M1;
  if(tlo>thi) return;
  progs++; u64 T=thi-tlo+1; tcount+=T;
  u64 nw=(T+63)/64;
  uint32_t idx[16];
  for(int g=0;g<G;g++) idx[g]=(uint32_t)((ph[g]+tlo%sq[g])%sq[g]);
  for(u64 w=0;w<nw;w++){
    u64 acc=~0ULL;
    for(int g=0;g<G;g++){ acc&=win[g][idx[g]]; uint32_t v=idx[g]+(64%sq[g]); if(v>=(uint32_t)sq[g]) v-=sq[g]; idx[g]=v; }
    if(!acc) continue;
    if(w==nw-1 && (T&63)) acc&=((1ULL<<(T&63))-1);
    if(!acc) continue;
    u64 tb=tlo+64*w;
    for(int j=G;j<nsieve && acc;j++){
      u64 q=sq[j]; u64 p=((r%q)*sinv[j] + tb%q)%q;
      acc&=win[j][p];
    }
    while(acc){ int b=__builtin_ctzll(acc); acc&=acc-1; surv++;
      printf("S %llu\n",(unsigned long long)(r+M1*(tb+b))); }
  }
}
static void dfs(int lev,u64 r,const uint32_t *ph){
  if(lev==nwheel){ leaf(r,ph); return; }
  uint32_t nph[16];
  for(int i=0;i<wn[lev];i++){
    u64 rr=r+wterm[lev][i]; int wrap=0; if(rr>=M1){ rr-=M1; wrap=1; }
    const uint32_t *c=wph[lev]+(size_t)i*G;
    /* phase t0 = r*M1^{-1} mod q is additive in r; subtracting M1 from r lowers it by 1 */
    for(int g=0;g<G;g++){ uint32_t q=(uint32_t)sq[g]; uint32_t v=ph[g]+c[g]+(wrap?q-1:0); if(v>=q) v-=q; if(v>=q) v-=q; nph[g]=v; }
    dfs(lev+1,rr,nph);
  }
}
int main(int argc,char**argv){
  if(argc<7){fprintf(stderr,"usage\n");return 1;}
  k1=atoi(argv[1]);k2=atoi(argv[2]);Xlo=strtoull(argv[3],0,10);Xhi=strtoull(argv[4],0,10);
  nwheel=atoi(argv[5]);nsieve=atoi(argv[6]);G=(argc>7)?atoi(argv[7]):8; GS=(argc>8)?atoi(argv[8]):1;
  if(Xlo<1) Xlo=1;
  /* informative primes */
  nq=0;
  for(int q=5;nq<MAXP && q<4000;q++){
    int pr=1; for(int d=2;d*d<=q;d++) if(q%d==0){pr=0;break;} if(!pr) continue;
    unsigned char *img=calloc(q,1),*a=malloc(q); int cnt=0;
    for(int s=0;s<q;s++) img[pmod(s,k2,q)]=1;
    for(int r=0;r<q;r++){ a[r]=img[pmod(r,k1,q)]; cnt+=a[r]; }
    free(img);
    if(cnt==q){ free(a); continue; }
    Q[nq]=q; al[nq]=a; nq++;
  }
  if(nwheel+nsieve>nq){fprintf(stderr,"not enough primes\n");return 1;}
  if(G>16) G=16; if(G*GS>nsieve) G=nsieve/GS;
  M1=1; for(int i=0;i<nwheel;i++){ if((u128)M1*Q[i]>((u128)1<<62)){fprintf(stderr,"M1 too big\n");return 1;} M1*=Q[i]; }
  /* sieve moduli: the first G moduli are products of GS consecutive primes each
     (allowed iff allowed for every prime factor); the rest are single primes */
  { int used=nwheel, nmod=0;
    while(used<nwheel+nsieve){
      int gs=(nmod<G)?GS:1; if(used+gs>nwheel+nsieve) gs=nwheel+nsieve-used;
      int m=1; for(int a=0;a<gs;a++) m*=Q[used+a];
      sq[nmod]=m; sinv[nmod]=inv(M1%m,m);
      unsigned char *pat=malloc(m);
      for(int s2=0;s2<m;s2++){ u64 xr=(u64)((u128)(M1%m)*s2%m); int ok=1;
        for(int a=0;a<gs;a++) if(!al[used+a][xr%Q[used+a]]) ok=0; pat[s2]=ok; }
      win[nmod]=malloc(sizeof(u64)*m);
      /* window of 64 bits starting at phase p, computed incrementally */
      { u64 v=0; for(int b=0;b<64;b++) if(pat[b%m]) v|=1ULL<<b; 
        for(int p=0;p<m;p++){ win[nmod][p]=v; v>>=1; if(pat[(p+64)%m]) v|=1ULL<<63; } }
      free(pat); used+=gs; nmod++;
    }
    nsieve=nmod; lastp=Q[used-1];
  }
  for(int i=0;i<nwheel;i++){
    int q=Q[i]; wq[i]=q; u64 Mi=M1/q; u64 e=(u64)((u128)Mi*inv(Mi%q,q)%M1);
    wn[i]=0; for(int r=0;r<q;r++) wn[i]+=al[i][r];
    wterm[i]=malloc(sizeof(u64)*wn[i]); wph[i]=malloc(sizeof(uint32_t)*wn[i]*(G>0?G:1));
    int c=0;
    for(int r=0;r<q;r++) if(al[i][r]){
      u64 t=(u64)((u128)e*r%M1); wterm[i][c]=t;
      for(int g=0;g<G;g++) wph[i][c*G+g]=(uint32_t)((t%sq[g])*sinv[g]%sq[g]);
      c++;
    }
  }
  uint32_t ph0[16]; memset(ph0,0,sizeof ph0);
  dfs(0,0,ph0);
  printf("END k1=%d k2=%d Xlo=%llu Xhi=%llu M1=%llu nwheel=%d nsieve=%d lastprime=%d progs=%llu tcount=%llu surv=%llu\n",
    k1,k2,(unsigned long long)Xlo,(unsigned long long)Xhi,(unsigned long long)M1,nwheel,nsieve,lastp,
    (unsigned long long)progs,(unsigned long long)tcount,(unsigned long long)surv);
  return 0;
}

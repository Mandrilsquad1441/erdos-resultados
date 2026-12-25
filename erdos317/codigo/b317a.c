// b317a.c  -- exact B(n) = min{|N|>0 : N = sum_{k<=n} d_k L_n/k, d_k in {-1,0,1}}
// Method A: split {1..n} into the "smooth" part S (all prime factors p with p^2<=n)
// and, for every prime p with p^2>n, the group G_p = {jp : 1<=j<=m_p}, m_p=floor(n/p).
//   D = lcm(S), P = prod of big primes, L = D*P.
//   N = P*a + sum_p c_p*(D/l_p)*(P/p),  a in A (smooth sums, numerator over D),
//   c_p in C_p = { sum_j d_{jp} * l_p/j },  l_p = lcm(1..m_p).
// For big p: N == c_p * w_p (mod p), w_p = (D/l_p)(P/p) mod p.
// Enumerate N>0 in increasing order through the CRT classes of the primes p>n/2,
// filter by all other big primes, then decide exactly: exists choice of c_p
// (consistent with N mod p) such that a = (N - sum ...)/P lies in A (bitset DP).
// a is computed modulo 2^64; |a| is bounded a priori by < 2^62 (asserted).
// usage: b317a n   -> prints one line with B(n) and a witness.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef __int128 i128;

static int n;
static int cmp128(const void*a,const void*b){ u128 x=*(const u128*)a,y=*(const u128*)b; return x<y?-1:(x>y?1:0); }
static int isprime(int x){ if(x<2) return 0; for(int d=2;d*d<=x;d++) if(x%d==0) return 0; return 1; }
static uint64_t gcdu(uint64_t a,uint64_t b){ while(b){uint64_t t=a%b;a=b;b=t;} return a; }
static long long modinv(long long a,long long m){ long long g=m,x=0,x1=1,a1=((a%m)+m)%m; long long b=a1;
  // extended Euclid on (b,m)
  long long r0=m,r1=b,s0=0,s1=1; while(r1){ long long q=r0/r1,t; t=r0-q*r1;r0=r1;r1=t; t=s0-q*s1;s0=s1;s1=t; }
  (void)g;(void)x;(void)x1; if(r0!=1){fprintf(stderr,"no inverse\n");exit(1);} return ((s0%m)+m)%m; }

// big prime data
#define MAXB 64
static int nb; static int bp[MAXB], bm[MAXB]; static long long bl[MAXB];
static int ncv[MAXB]; static int *cv[MAXB];          // distinct values of C_p
static uint32_t *cpos[MAXB], *cneg[MAXB];            // representative delta masks per value
static int *resstart[MAXB], *reslist[MAXB];          // values grouped by residue class of N mod p
static long long wp[MAXB];
static uint64_t coef64[MAXB];                         // (D/l_p)*(P/p) mod 2^64
static unsigned char *allowed[MAXB];                  // allowed residue of N mod p
// smooth part
static int ns; static int sk[256]; static uint64_t D; static int64_t Amax;
static uint64_t **layer; static size_t nwords;        // layer[i] = bitset after first i smooth items
static uint64_t Pinv64;

static inline int getbit(uint64_t *bs,int64_t v){ uint64_t i=(uint64_t)(v+Amax); return (bs[i>>6]>>(i&63))&1; }

int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage\n");return 1;}
  n=atoi(argv[1]); if(n<4){fprintf(stderr,"need n>=4\n");return 1;}
  // primes
  int small[64],nsm=0; nb=0;
  for(int p=2;p<=n;p++) if(isprime(p)){ if((long)p*p<=n) small[nsm++]=p; else { bp[nb]=p; bm[nb]=n/p; nb++; } }
  // D
  D=1; for(int i=0;i<nsm;i++){ long long q=small[i]; while(q*small[i]<=n) q*=small[i]; D*=q; }
  // smooth numbers
  ns=0; for(int k=1;k<=n;k++){ int x=k; for(int i=0;i<nsm;i++) while(x%small[i]==0) x/=small[i]; if(x==1) sk[ns++]=k; }
  Amax=0; for(int i=0;i<ns;i++){ if(D%sk[i]){fprintf(stderr,"D err\n");return 1;} Amax+=D/sk[i]; }
  uint64_t nbits=2*(uint64_t)Amax+1; nwords=(nbits+63)/64;
  layer=malloc(sizeof(uint64_t*)*(ns+1));
  for(int i=0;i<=ns;i++){ layer[i]=calloc(nwords,8); if(!layer[i]){fprintf(stderr,"oom\n");return 1;} }
  { uint64_t i0=(uint64_t)Amax; layer[0][i0>>6]|=1ULL<<(i0&63); }
  for(int i=0;i<ns;i++){
    uint64_t s=D/sk[i]; uint64_t *src=layer[i],*dst=layer[i+1];
    memcpy(dst,src,nwords*8);
    uint64_t ws=s>>6; int bs=s&63;
    // dst |= src<<s  and src>>s
    for(size_t w=0;w<nwords;w++){
      uint64_t v=src[w]; if(!v) continue;
      // shift up by s bits
      size_t t=w+ws; if(t<nwords){ dst[t]|=v<<bs; if(bs && t+1<nwords) dst[t+1]|=v>>(64-bs); }
      // shift down by s bits
      if(w>=ws){ size_t u=w-ws; dst[u]|=v>>bs; if(bs && u>=1) dst[u-1]|=v<<(64-bs); }
    }
  }
  uint64_t *A=layer[ns];
  // largest symmetric interval around 0 contained in A (statistic only)
  int64_t I=0; while(I<Amax && getbit(A,I+1) && getbit(A,-(I+1))) I++;
  // big prime groups
  uint64_t P64=1; for(int i=0;i<nb;i++) P64*= (uint64_t)bp[i];
  // inverse of P mod 2^64 (P odd since big primes are odd for n>=4)
  if(!(P64&1)){ /* n<4: 2 is big */ }
  Pinv64=1; if(P64&1){ uint64_t x=P64; uint64_t y=1; for(int it=0;it<7;it++) y*=2-x*y; Pinv64=y; }
  double maxabs=0;
  for(int i=0;i<nb;i++){
    int p=bp[i], m=bm[i]; long long l=1; for(int j=1;j<=m;j++) l=l/gcdu(l,j)*j; bl[i]=l;
    if(D%l){fprintf(stderr,"l_p does not divide D\n");return 1;}
    double H=0; for(int j=1;j<=m;j++) H+=1.0/j; int R=(int)(l*H+1.5);
    int *seen=calloc(2*R+1,sizeof(int)); uint32_t *sp=calloc(2*R+1,4),*sn=calloc(2*R+1,4);
    long long tot=1; for(int j=0;j<m;j++) tot*=3;
    for(long long t=0;t<tot;t++){ long long x=t, c=0; uint32_t pm=0,nm=0;
      for(int j=1;j<=m;j++){ int d=(int)(x%3)-1; x/=3; c+=d*(l/j); if(d==1) pm|=1u<<j; if(d==-1) nm|=1u<<j; }
      if(!seen[c+R]){ seen[c+R]=1; sp[c+R]=pm; sn[c+R]=nm; } }
    int cnt=0; for(int v=0;v<=2*R;v++) if(seen[v]) cnt++;
    ncv[i]=cnt; cv[i]=malloc(sizeof(int)*cnt); cpos[i]=malloc(4*cnt); cneg[i]=malloc(4*cnt);
    cnt=0; for(int v=0;v<=2*R;v++) if(seen[v]){ cv[i][cnt]=v-R; cpos[i][cnt]=sp[v]; cneg[i][cnt]=sn[v]; cnt++; }
    free(seen);free(sp);free(sn);
    // w_p
    long long Pp=1; for(int k=0;k<nb;k++) if(k!=i) Pp=(Pp*(bp[k]%p))%p;
    wp[i]=((long long)((D/l)%p)*Pp)%p;
    uint64_t Pp64=1; for(int k=0;k<nb;k++) if(k!=i) Pp64*=(uint64_t)bp[k];
    coef64[i]=(uint64_t)(D/l)*Pp64;
    // group values by residue of N
    resstart[i]=calloc(p+1,sizeof(int)); reslist[i]=malloc(sizeof(int)*ncv[i]); allowed[i]=calloc(p,1);
    int *cntr=calloc(p,sizeof(int));
    for(int t=0;t<ncv[i];t++){ long long r=(( (long long)cv[i][t]%p + p)%p * wp[i])%p; cntr[r]++; allowed[i][r]=1; }
    for(int r=0;r<p;r++) resstart[i][r+1]=resstart[i][r]+cntr[r];
    memset(cntr,0,sizeof(int)*p);
    for(int t=0;t<ncv[i];t++){ long long r=(( (long long)cv[i][t]%p + p)%p * wp[i])%p; reslist[i][resstart[i][r]+cntr[r]++]=t; }
    free(cntr);
    double mx=0; for(int t=0;t<ncv[i];t++){ double v=fabs((double)cv[i][t]); if(v>mx) mx=v; }
    maxabs+= mx*(double)(D/l)/p;
  }
  // top primes: m_p==1
  int top[MAXB],nt=0, rest[MAXB],nr=0;
  for(int i=0;i<nb;i++){ if(bm[i]==1) top[nt++]=i; else rest[nr++]=i; }
  // order rest by selectivity (allowed fraction ascending)
  double frac[MAXB];
  for(int i=0;i<nb;i++){ int c=0; for(int r=0;r<bp[i];r++) c+=allowed[i][r]; frac[i]=(double)c/bp[i]; }
  for(int a=0;a<nr;a++) for(int b=a+1;b<nr;b++) if(frac[rest[b]]<frac[rest[a]]){int t=rest[a];rest[a]=rest[b];rest[b]=t;}
  // CRT classes mod Q
  u128 Q=1; for(int t=0;t<nt;t++) Q*= (u128)bp[top[t]];
  size_t ncls=1; for(int t=0;t<nt;t++) ncls*=3;
  u128 *cls=malloc(sizeof(u128)*ncls); if(!cls){fprintf(stderr,"oom cls\n");return 1;}
  cls[0]=0; size_t cur=1; u128 Mcur=1;
  for(int t=0;t<nt;t++){ int i=top[t]; long long p=bp[i];
    long long res3[3]={0, wp[i]%p, (p-wp[i])%p};
    long long Minv=modinv((long long)(Mcur%p),p);
    for(size_t z=0;z<cur;z++){ u128 x=cls[z]; long long xr=(long long)(x%p);
      for(int e=2;e>=0;e--){ long long r=res3[e]; long long tt=((r-xr)%p+p)%p; tt=(tt*Minv)%p;
        u128 y=x+(u128)tt*Mcur; if(e==0) cls[z]=y; else cls[cur*e+z]=y; } }
    cur*=3; Mcur*=(u128)p; }
  // sort
  qsort(cls,ncls,sizeof(u128),cmp128);
  if(maxabs+1.0 > 4.0e18){fprintf(stderr,"bound too large\n");return 1;}
  // enumeration
  long long candidates=0, passed=0, dfsnodes=0;
  int choice[MAXB];
  for(unsigned long long per=0;;per++){
    for(size_t z=0;z<ncls;z++){
      u128 N=(u128)per*Q+cls[z]; if(N==0) continue;
      candidates++;
      int ok=1; for(int a=0;a<nr;a++){ int i=rest[a]; if(!allowed[i][(int)(N%bp[i])]){ok=0;break;} }
      if(!ok) continue;
      passed++;
      // N/P must be < 1 for the bound; check N < 2^62 trivially implies |N/P| small; assert N < P64 when P fits? use double
      // unique choices for top primes
      uint64_t base=(uint64_t)N;  // N mod 2^64
      for(int t=0;t<nt;t++){ int i=top[t]; int r=(int)(N%bp[i]); int s=resstart[i][r]; if(resstart[i][r+1]-s!=1){fprintf(stderr,"top not unique\n");return 1;}
        int idx=reslist[i][s]; choice[i]=idx; base-= (uint64_t)(int64_t)cv[i][idx]*coef64[i]; }
      // DFS over rest
      int found=0; int depth=0; int pos[MAXB]; uint64_t acc[MAXB+1]; acc[0]=base;
      int rr[MAXB]; for(int a=0;a<nr;a++) rr[a]=(int)(N%bp[rest[a]]);
      if(nr>0) pos[0]=resstart[rest[0]][rr[0]]-1;
      if(nr==0){ int64_t av=(int64_t)(base*Pinv64); dfsnodes++; if(av>=-Amax&&av<=Amax&&getbit(A,av)) found=1; }
      while(nr>0 && depth>=0){
        int i=rest[depth];
        pos[depth]++;
        if(pos[depth]>=resstart[i][rr[depth]+1]){ depth--; continue; }
        int idx=reslist[i][pos[depth]]; choice[i]=idx;
        acc[depth+1]=acc[depth]-(uint64_t)(int64_t)cv[i][idx]*coef64[i];
        if(depth==nr-1){ dfsnodes++; int64_t av=(int64_t)(acc[depth+1]*Pinv64);
          if(av>=-Amax && av<=Amax && getbit(A,av)){ found=1; break; } }
        else { depth++; pos[depth]=resstart[rest[depth]][rr[depth]]-1; }
      }
      if(!found) continue;
      // reconstruct witness
      uint64_t fin=(uint64_t)N; for(int i=0;i<nb;i++) fin-=(uint64_t)(int64_t)cv[i][choice[i]]*coef64[i];
      int64_t av=(int64_t)(fin*Pinv64);
      signed char dl[1024]; memset(dl,0,sizeof dl);
      for(int i=0;i<nb;i++){ for(int j=1;j<=bm[i];j++){ if(cpos[i][choice[i]]>>j&1) dl[j*bp[i]]=1; if(cneg[i][choice[i]]>>j&1) dl[j*bp[i]]=-1; } }
      int64_t v=av; for(int s=ns-1;s>=0;s--){ int64_t st=(int64_t)(D/sk[s]);
        if(getbit(layer[s],v)) { }
        else if(v-st>=-Amax && v-st<=Amax && getbit(layer[s],v-st)){ dl[sk[s]]=1; v-=st; }
        else if(v+st>=-Amax && v+st<=Amax && getbit(layer[s],v+st)){ dl[sk[s]]=-1; v+=st; }
        else { fprintf(stderr,"reconstruct fail\n"); return 1; } }
      if(v!=0){fprintf(stderr,"reconstruct nonzero\n");return 1;}
      // print
      char buf[64]; int bl2=0; u128 x=N; char tmp[64]; int tl=0; while(x){ tmp[tl++]='0'+(int)(x%10); x/=10; } while(tl) buf[bl2++]=tmp[--tl]; buf[bl2]=0;
      printf("n=%d B=%s cand=%lld passed=%lld dfs=%lld ns=%d D=%llu Amax=%lld I=%lld nb=%d ntop=%d bound=%.3g pos=",n,buf,candidates,passed,dfsnodes,ns,(unsigned long long)D,(long long)Amax,(long long)I,nb,nt,maxabs);
      int first=1; for(int k=1;k<=n;k++) if(dl[k]==1){ printf(first?"%d":",%d",k); first=0; }
      printf(" neg="); first=1; for(int k=1;k<=n;k++) if(dl[k]==-1){ printf(first?"%d":",%d",k); first=0; }
      printf("\n"); return 0;
    }
  }
}

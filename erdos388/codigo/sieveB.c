/* sieveB.c -- Erdos #388, program B (written separately from sieveA.c).
   Necessary condition used: if F1(x)=x(x+1)..(x+k1-1) equals F2(y)=y(y+1)..(y+k2-1)
   for integers x,y, then for every prime q the residue F1(x) mod q is a value of F2 mod q.
   Differences from program A:
     * F1, F2 are evaluated mod q from their expanded coefficients (Horner);
     * for k2=4 the value set is obtained from the identity
         y(y+1)(y+2)(y+3) = z^2-1,  z=y^2+3y+1,  (2y+3)^2 = 4z+5
       (v is a value mod q  <=>  some z with z^2=v+1 has 4z+5 a square mod q);
     * residues of x modulo the wheel are built Garner-style (r' = r + M*j);
     * the progression x = r + M*t is sieved with one periodic bit string per prime,
       read at an arbitrary bit offset (no window tables, no composite moduli),
       and the offset of every prime is computed from r directly.
   usage: sieveB k1 k2 Xlo Xhi W S [FRONT]  (W wheel primes, S sieving primes,
          FRONT = how many of them are applied word-wise, default 8, at most 16)
   prints "C x" for each surviving x and a final "FIN ..." line. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long ull;
#define NP 420
#define MAXFRONT 16
static int FRONT=8;   /* number of primes applied word-wise (optional 7th argument) */
static int K1,K2,W,S; static ull XL,XH;
static int pr[NP]; static unsigned char *ok[NP]; static int np=0;
static ull Mw[40];            /* Mw[i] = product of the first i wheel primes */
static int sp[NP]; static ull *rep[NP]; static ull minv[NP];
static ull nprog=0,nt=0,nsurv=0;

static void expand(int k,int q,int *c){ /* coefficients of x(x+1)...(x+k-1) mod q, c[0..k] */
  for(int i=0;i<=k;i++) c[i]=0; c[0]=1;                 /* polynomial 1 */
  for(int a=0;a<k;a++){ /* multiply by (x+a) */
    for(int i=a+1;i>=1;i--) c[i]=(int)(((long long)c[i]*a + c[i-1])%q);
    c[0]=(int)((long long)c[0]*a%q);
  }
}
static int horner(const int *c,int k,int x,int q){ long long r=0; for(int i=k;i>=0;i--) r=(r*x+c[i])%q; return (int)r; }
static ull modinv(ull a,ull q){ /* q prime: a^(q-2) */
  ull r=1,b=a%q,e=q-2; while(e){ if(e&1) r=r*b%q; b=b*b%q; e>>=1; } return r; }

static void progression(ull r){
  ull M=Mw[W];
  if(r>XH) return;
  ull t0=(r>=XL)?0:(XL-r+M-1)/M, t1=(XH-r)/M;
  if(t0>t1) return;
  nprog++; ull T=t1-t0+1; nt+=T; ull words=(T+63)>>6;
  unsigned a[MAXFRONT],b[MAXFRONT];
  int F=(S<FRONT)?S:FRONT;
  for(int i=0;i<F;i++){ ull q=sp[i]; ull pos=((r%q)*minv[i]+t0)%q; a[i]=(unsigned)(pos>>6); b[i]=(unsigned)(pos&63); }
  for(ull w=0;w<words;w++){
    ull m=~0ULL;
    for(int i=0;i<F;i++){
      unsigned q=(unsigned)sp[i]; unsigned ai=a[i]; unsigned an=ai+1; if(an==q) an=0;
      ull lo=rep[i][ai], hi=rep[i][an];
      m&= b[i]? ((lo>>b[i])|(hi<<(64-b[i]))) : lo;
      a[i]=an;
    }
    if(!m) continue;
    ull tbase=t0+(w<<6);
    while(m){ int bit=__builtin_ctzll(m); m&=m-1;
      ull t=tbase+bit; if(t>t1) break;
      ull x=r+M*t; int good=1;
      for(int i=F;i<S && good;i++){ /* remaining primes: direct table lookup of x mod q */
        int q=sp[i]; good=ok[W+i][x%q]; }
      if(good){ nsurv++; printf("C %llu\n",x); }
    }
  }
}
static void build(int lev,ull r){
  if(lev==W){ progression(r); return; }
  int q=pr[lev]; ull M=Mw[lev]; unsigned step=(unsigned)(M%q), cur=(unsigned)(r%q);
  for(int j=0;j<q;j++){
    if(ok[lev][cur]) build(lev+1,r+M*(ull)j);
    cur+=step; if(cur>=(unsigned)q) cur-=q;
  }
}
int main(int argc,char**argv){
  if(argc!=7 && argc!=8){ fprintf(stderr,"usage: sieveB k1 k2 Xlo Xhi W S [FRONT]\n"); return 2; }
  if(argc==8){ FRONT=atoi(argv[7]); if(FRONT<1||FRONT>MAXFRONT) return 2; }
  K1=atoi(argv[1]); K2=atoi(argv[2]); XL=strtoull(argv[3],0,10); XH=strtoull(argv[4],0,10); W=atoi(argv[5]); S=atoi(argv[6]);
  if(XL==0) XL=1;
  int c1[128],c2[128];
  for(int q=5;np<W+S;q+=2){
    int isp=1; for(int d=3;d*d<=q;d+=2) if(q%d==0) isp=0; if(q%3==0) isp=(q==3); if(!isp) continue;
    if(q>5000){ fprintf(stderr,"ran out of primes\n"); return 2; }
    unsigned char *val=calloc(q,1), *t=malloc(q);
    if(K2==4){
      unsigned char *sq=calloc(q,1); for(int u=0;u<q;u++) sq[(int)((long long)u*u%q)]=1;
      for(int z=0;z<q;z++) if(sq[(4*z+5)%q]) val[(int)(((long long)z*z+q-1)%q)]=1;
      free(sq);
    } else { expand(K2,q,c2); for(int y=0;y<q;y++) val[horner(c2,K2,y,q)]=1; }
    expand(K1,q,c1); int cnt=0;
    for(int x=0;x<q;x++){ t[x]=val[horner(c1,K1,x,q)]; cnt+=t[x]; }
    free(val);
    if(cnt==q){ free(t); continue; }      /* prime gives no information */
    pr[np]=q; ok[np]=t; np++;
  }
  Mw[0]=1; for(int i=0;i<W;i++){ if(Mw[i]>(1ULL<<62)/pr[i]){ fprintf(stderr,"wheel too large\n"); return 2; } Mw[i+1]=Mw[i]*pr[i]; }
  for(int i=0;i<S;i++){
    int q=pr[W+i]; sp[i]=q; ull mm=Mw[W]%q; minv[i]=modinv(mm,q);
    rep[i]=calloc(q,sizeof(ull));
    for(long long pos=0;pos<64LL*q;pos++){ int s=(int)(pos%q); int xr=(int)(mm*s%q); if(ok[W+i][xr]) rep[i][pos>>6]|=1ULL<<(pos&63); }
  }
  build(0,0);
  printf("FIN k1=%d k2=%d Xlo=%llu Xhi=%llu wheel=%llu W=%d S=%d maxprime=%d progressions=%llu tvalues=%llu survivors=%llu\n",
         K1,K2,XL,XH,Mw[W],W,S,pr[W+S-1],nprog,nt,nsurv);
  return 0;
}

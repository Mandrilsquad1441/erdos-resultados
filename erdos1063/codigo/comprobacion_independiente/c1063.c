/* Coordinator's independent minimality search for Erdos #1063 (written without reading progA/progB).
   Finds ALL n in [2k, X] such that exactly one of n-i (0<=i<k) fails to divide C(n,k).
   Necessary conditions used (Lemma U of the write-up, re-derived and re-proved by me):
     for a solution with exception e and a prime p<=k (J=floor(log_p k), L=floor(log_p max(e,k-1-e)),
     tau(n)=#{1<=j<=J : n mod p^j < k mod p^j}):  tau(n)=J  or  v_p(n-e) >= max(L+1, L+J-tau(n)).
     For p|k, tau<J always, and L+1>=J, so n = e (mod p^{E_p}) with E_p = max(L+1, L+J-tau(e)).
   Every surviving candidate is tested exactly: t_p = sum_j [n mod p^j < k mod p^j], i fails iff v_p(n-i) > t_p for some p<=k.
   Enumeration: n = e + D t; residues of t modulo a product M = M1*M2 of prime powers p^J (p not dividing k), two sorted lists. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static int k, np, P[64], Jp[64], Qp[64], divk[64];
static u128 X;
static void pr(u128 x, char *s){ char b[64]; int i=63; b[i]=0; if(!x){strcpy(s,"0");return;} while(x){ b[--i]='0'+(int)(x%10); x/=10;} strcpy(s,b+i); }
static u128 parse(const char*s){ u128 x=0; while(*s) x=x*10+(*s++-'0'); return x; }
static int tau_of(int pi, u128 n){ int p=P[pi], c=0; u64 pj=1; for(int j=1;j<=Jp[pi];j++){ pj*=p; if ((u64)(n%pj) < (u64)(k%pj)) c++; } return c; }
static int vp(u128 x, int p){ int v=0; if(!x) return 1000; while(x%p==0){ x/=p; v++; } return v; }
static long long nexact=0;
/* exact status: returns number of failing indices, *who = the failing index if exactly one */
static int exact(u128 n, int *who){
  static char fail[400]; memset(fail,0,k);
  for (int pi=0; pi<np; pi++){ int p=P[pi]; int t=0; u128 pj=1;
    while (pj <= n / p){ pj*=p; if (n%pj < (u128)(k%pj)) t++; }  /* p^j <= n; for p^j > n, n mod p^j = n >= 2k > k mod p^j */
    for (int i=0;i<k;i++) if (!fail[i] && vp(n-i,p) > t) fail[i]=1; }
  int c=0; for (int i=0;i<k;i++) if (fail[i]){ c++; *who=i; } nexact++; return c; }
static u64 inv_mod(u64 a, u64 m){ /* a^{-1} mod m, gcd=1 */ __int128 t=0,nt=1, r=m, nr=a%m; while(nr){ __int128 q=r/nr, tmp; tmp=t-q*nt; t=nt; nt=tmp; tmp=r-q*nr; r=nr; nr=tmp; } if(t<0) t+=m; return (u64)t; }
typedef struct { u64 m; u64 *r; size_t n; } RL;
static RL build(int *idx, int cnt, char allow[][200], u128 D, int e){
  RL L; L.m=1; L.n=1; L.r=malloc(sizeof(u64)); L.r[0]=0;
  for (int c=0;c<cnt;c++){ int pi=idx[c]; u64 q=Qp[pi]; u64 Dq=(u64)(D%q), Dinv=inv_mod(Dq,q);
    u64 tr[200]; int s=0; for (u64 r=0;r<q;r++) if (allow[pi][r]) tr[s++] = (u64)(( (u128)((r + q*1000 - (u64)(e%q))%q) * Dinv) % q);
    u64 *nr=malloc(sizeof(u64)*L.n*s); size_t z=0; u64 minv=inv_mod(L.m%q,q);
    for (size_t a=0;a<L.n;a++) for (int b=0;b<s;b++){ u64 x=L.r[a]; u64 d=(u64)((tr[b] + q - x%q)%q); u64 h=(u64)(((u128)d*minv)%q); nr[z++] = x + L.m*h; }
    free(L.r); L.r=nr; L.n=z; L.m*=q; }
  return L; }
static int cmpu(const void*a,const void*b){ u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y; }
static size_t lb(u64*a,size_t n,u128 v){ size_t lo=0,hi=n; while(lo<hi){ size_t mid=(lo+hi)/2; if((u128)a[mid]<v) lo=mid+1; else hi=mid; } return lo; }
int main(int argc,char**argv){
  k=atoi(argv[1]); X=parse(argv[2]); int e_lo=0, e_hi=k-1; if(argc>4){ e_lo=atoi(argv[3]); e_hi=atoi(argv[4]); }
  for (int p=2;p<=k;p++){ int ok=1; for(int d=2;d*d<=p;d++) if(p%d==0){ok=0;break;} if(!ok) continue;
    P[np]=p; int J=0; long q=1; while (q*p<=k){ q*=p; J++; } Jp[np]=J; Qp[np]=(int)q; divk[np]=(k%p==0); np++; }
  long long ncand=0, nsol=0; u128 best=0; char bs[64];
  static char allow[64][200];
  for (int e=e_lo;e<=e_hi;e++){
    int m = (e > k-1-e) ? e : k-1-e;
    int L[64]; for (int pi=0;pi<np;pi++){ int p=P[pi], l=0; long q=p; while (q<=m){ q*=p; l++; } L[pi]=l; }
    u128 D=1; int bad=0;
    for (int pi=0;pi<np;pi++) if (divk[pi]){ int p=P[pi]; int te=tau_of(pi,(u128)e); int E=L[pi]+1; if (L[pi]+Jp[pi]-te>E) E=L[pi]+Jp[pi]-te;
        for (int j=0;j<E;j++){ if (D > X) {bad=1;break;} D*=p; } }
    if (bad || D > X) continue;
    u128 t0 = (2*(u128)k > (u128)e) ? (2*(u128)k - e + D - 1)/D : 0;
    if ((u128)e > X) continue; u128 T = (X - e)/D; if (T < t0) continue;
    /* allowed residues of n mod q for p not dividing k */
    int sidx[64], ns=0; double cost[64];
    for (int pi=0;pi<np;pi++) if (!divk[pi]){ int q=Qp[pi], s=0;
        for (int r=0;r<q;r++){ allow[pi][r] = (tau_of(pi,(u128)r)==Jp[pi]) || (r == e%q); s+=allow[pi][r]; }
        sidx[ns]=pi; cost[ns]= log((double)s)/log((double)q); ns++; }
    /* order primes by residues-per-modulus-bit; pick greedily while the estimated cost drops */
    for (int a=0;a<ns;a++) for (int b=a+1;b<ns;b++) if (cost[b]<cost[a]){ double tc=cost[a]; cost[a]=cost[b]; cost[b]=tc; int ti=sidx[a]; sidx[a]=sidx[b]; sidx[b]=ti; }
    int g1[64],g2[64],n1=0,n2=0; double lm1=0,lm2=0,ls1=0,ls2=0, range=(double)(T-t0+1);
    double cur = range;
    for (int a=0;a<ns;a++){ int pi=sidx[a]; int q=Qp[pi], s=0; for(int r=0;r<q;r++) s+=allow[pi][r];
      double lq=log((double)q), lsz=log((double)s);
      /* try adding to the smaller list */
      int to1 = (ls1 <= ls2); if (to1 && lm1+lq > 62*log(2.0)) to1=0; if (!to1 && lm2+lq > 62*log(2.0)) { if (lm1+lq <= 62*log(2.0)) to1=1; else continue; }
      double nl1=ls1+(to1?lsz:0), nl2=ls2+(to1?0:lsz), nm=lm1+lm2+lq;
      double outs = exp(nl1+nl2-nm)*range; if (nm < log(range)) outs = exp(nl1+nl2)*ceil(range/exp(nm));
      double nc = exp(nl1)+exp(nl2)+outs;
      if (nc < cur*0.98 || (exp(nl1)+exp(nl2) < 2e6 && outs < cur)) { cur=nc; if (to1){ g1[n1++]=pi; lm1+=lq; ls1+=lsz; } else { g2[n2++]=pi; lm2+=lq; ls2+=lsz; } }
      else if (exp(nl1)+exp(nl2) > 4e7) break; }
    RL A=build(g1,n1,allow,D,e), B=build(g2,n2,allow,D,e);
    u128 M=(u128)A.m*B.m; u64 i21 = (A.m>1)? inv_mod(B.m%A.m, A.m) : 0, i12 = (B.m>1)? inv_mod(A.m%B.m, B.m) : 0;   /* inverse of the other modulus; 0 only when the modulus is 1 */
    for (size_t i=0;i<A.n;i++) A.r[i] = (A.m==1)?0:(u64)(((u128)A.r[i]*i21)%A.m);   /* a = B.m * A.r[i] (mod M) */
    for (size_t i=0;i<B.n;i++) B.r[i] = (B.m==1)?0:(u64)(((u128)B.r[i]*i12)%B.m);   /* b = A.m * B.r[i] */
    /* sort b-values as u128 = A.m*B.r : sorting B.r is equivalent */
    qsort(B.r,B.n,sizeof(u64),cmpu);
    for (size_t i=0;i<A.n;i++){ u128 a=(u128)B.m*A.r[i];
      /* t = (a + A.m*br) mod M, all t in [t0,T]; t = base + j*M */
      if (M > T){ /* each residue gives at most one t */
        for (int w=0; w<2; w++){ /* a+b in [t0+wM, T+wM] */
          u128 lo = t0 + (w? M:0), hi = T + (w? M:0); if (hi < a) continue; u128 blo = (lo > a)? lo-a : 0, bhi = hi - a;
          size_t s0 = lb(B.r,B.n,(blo + A.m - 1)/A.m), s1 = lb(B.r,B.n, bhi/A.m + 1);
          for (size_t s=s0;s<s1;s++){ u128 t = a + (u128)A.m*B.r[s] - (w? M:0); if (t<t0||t>T) continue;
            u128 n = e + D*t; ncand++;
            int okc=1; for (int c=0;c<ns && okc;c++){ int pi=sidx[c]; int q=Qp[pi]; int r=(int)(n%q); if(!allow[pi][r]) okc=0;
                else { int tn=tau_of(pi,n); if (tn!=Jp[pi]){ int need=L[pi]+1; if (L[pi]+Jp[pi]-tn>need) need=L[pi]+Jp[pi]-tn; if (vp(n-e,P[pi])<need) okc=0; } } }
            if (!okc) continue; int who=-1; int nf=exact(n,&who);
            if (nf==1){ nsol++; if (!best || n<best) best=n; pr(n,bs); printf("SOL k=%d n=%s exception=%d (searched e=%d)\n",k,bs,who,e); } } }
      } else { for (size_t s=0;s<B.n;s++){ u128 base = (a + (u128)A.m*B.r[s]) % M; u128 j0 = (base>=t0)?0:(t0-base+M-1)/M;
          for (u128 t = base + j0*M; t<=T; t+=M){ u128 n=e+D*t; ncand++;
            int okc=1; for (int c=0;c<ns && okc;c++){ int pi=sidx[c]; int q=Qp[pi]; int r=(int)(n%q); if(!allow[pi][r]) okc=0;
                else { int tn=tau_of(pi,n); if (tn!=Jp[pi]){ int need=L[pi]+1; if (L[pi]+Jp[pi]-tn>need) need=L[pi]+Jp[pi]-tn; if (vp(n-e,P[pi])<need) okc=0; } } }
            if (!okc) continue; int who=-1; int nf=exact(n,&who);
            if (nf==1){ nsol++; if (!best || n<best) best=n; pr(n,bs); printf("SOL k=%d n=%s exception=%d (searched e=%d)\n",k,bs,who,e); } } } }
    }
    free(A.r); free(B.r);
  }
  pr(best,bs); printf("DONE k=%d X=%s e=%d..%d solutions=%lld min=%s candidates=%lld exact_checks=%lld\n",k,argv[2],e_lo,e_hi,nsol,nsol?bs:"none",ncand,nexact);
  return 0; }

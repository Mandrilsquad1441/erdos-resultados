// tau_census.c -- Program A for Erdos #826 (exhaustive; uses no candidate lemma).
// For every n in [N0, N1] with tau(n+1) <= 3 it computes tau(n+k), 1 <= k <= KMAX (=4096),
// with a segmented divisor-count sieve and tests tau(n+k) <= 3k and tau(n+k) <= 2k.
// Elementary cutoff (write-up, Lemma 1): for n <= 1e12, checking k <= 4096
// decides "for every k >= 1" for C = 2 and C = 3.
// tau(m) = prod_{p <= r} (v_p(m)+1) * (2 if m has a prime factor > r), r = isqrt(N1+KMAX+1);
// the factor > r (at most one) is detected by a fixed-point log2 deficit.
// Primes 2,3,5,7 up to exponents 5,3,2,2 are pre-sieved through a periodic pattern.
// Output: survivor counts after k <= j (j <= 40) for C=3 (SURV3) and C=2 (SURV2), and every n
// passing all k <= KMAX (SOL3 / SOL2 lines).  (Only comments differ from the binary that was run.)
// Usage: ./tau_census N0 N1
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
#define KMAX 4096
#define S (1u<<21)
#define W (S+KMAX+8)
#define JT 40
typedef struct { uint16_t t, l; } cell;
#define PM (32u*27u*25u*49u)  /* 1058400 */
int main(int argc,char**argv){
  u64 N0=strtoull(argv[1],0,10), N1=strtoull(argv[2],0,10);
  u64 top=N1+KMAX+1; u64 r=(u64)sqrtl((long double)top); while(r*r>top) r--; while((r+1)*(r+1)<=top) r++;
  char*c=calloc(r+1,1); uint32_t*pr=malloc(sizeof(uint32_t)*(r/2+100)); uint16_t*lp=malloc(sizeof(uint16_t)*(r/2+100)); int np=0;
  for(u64 i=2;i<=r;i++) if(!c[i]){ pr[np]=(uint32_t)i; lp[np]=(uint16_t)llround(log2((double)i)*64.0); np++; for(u64 j=i*i;j<=r;j+=i) c[j]=1; }
  free(c);
  // pattern for 2^5,3^3,5^2,7^2 (period PM), stored twice for wrap-free copying
  u64 PLEN=(u64)PM+W+16; cell*pat=malloc(sizeof(cell)*PLEN);
  { const int pp[4]={2,3,5,7}, cap[4]={5,3,2,2};
    for(u64 x=0;x<PLEN;x++){ unsigned t=1,l=0; u64 y=x%PM; if(y==0) y=PM; // y==0 means divisible by all caps
      for(int a=0;a<4;a++){ int e=0; u64 z=y; while(e<cap[a] && z%pp[a]==0){ z/=pp[a]; e++; } if(y==PM) e=cap[a]; t*=(e+1); l+=e*lp[a]; }
      pat[x].t=(uint16_t)t; pat[x].l=(uint16_t)l; } }
  // explicit levels: (prime index, exponent e, modulus p^e) for all p^e <= top except pattern-covered ones
  int nlev=0, caplev=np*2+4096; uint32_t*lvi=malloc(sizeof(uint32_t)*caplev); uint8_t*lve=malloc(caplev); u64*lvm=malloc(sizeof(u64)*caplev); u64*nxt=malloc(sizeof(u64)*caplev);
  for(int i=0;i<np;i++){ u64 p=pr[i]; int e0=1; if(p==2) e0=6; else if(p==3) e0=4; else if(p==5||p==7) e0=3;
    u64 pk=1; int e=0; while(1){ if(pk>top/p) break; pk*=p; e++; if(e>=e0){ if(nlev==caplev){caplev*=2; lvi=realloc(lvi,4*caplev); lve=realloc(lve,caplev); lvm=realloc(lvm,8*caplev); nxt=realloc(nxt,8*caplev);} lvi[nlev]=i; lve[nlev]=(uint8_t)e; lvm[nlev]=pk; nlev++; } } }
  // initialise next multiples >= N0+1
  for(int v=0;v<nlev;v++){ u64 m=lvm[v]; u64 L=N0+1; nxt[v]=((L+m-1)/m)*m; }
  cell*a=malloc(sizeof(cell)*W);
  uint32_t*cand=malloc(sizeof(uint32_t)*W);
  u64 surv2[JT+1]={0}, surv3[JT+1]={0}; u64 nsol2=0,nsol3=0; unsigned maxtau=0;
  for(u64 A=N0; A<=N1; A+=S){
    u64 nS = (N1-A+1<S)? (N1-A+1) : S;
    u64 L=A+1, H=A+nS-1+KMAX; u64 w=H-L+1;
    u64 off=L%PM; if(off+w>PLEN){ fprintf(stderr,"window too large for pattern\n"); return 1; }
    memcpy(a, pat+off, sizeof(cell)*w);
    // levels: for multiples of each level modulus in [L,H]; the next multiple is carried across segments.
    // Windows overlap by KMAX, so the carried pointer must restart at L: we recompute it from the stored
    // value: nxt[v] is the first multiple >= (previous L); advance to >= L.
    for(int v=0;v<nlev;v++){
      u64 m=lvm[v]; u64 x=nxt[v]; if(x<L){ x += ((L-x+m-1)/m)*m; }
      if(x>H){ nxt[v]=x; continue; }
      int i=lvi[v], e=lve[v]; uint16_t l=lp[i];
      if(e==1){ for(;x<=H;x+=m){ cell*q=&a[x-L]; q->t<<=1; q->l+=l; } }
      else { for(;x<=H;x+=m){ cell*q=&a[x-L]; q->t=(uint16_t)(q->t/e*(e+1)); q->l+=l; } }
      // next segment starts at L' = L+S; remember first multiple >= L'
      u64 Ln=L+S; u64 y=x; // x is first multiple > H >= Ln-1 ... recompute safely
      if(y>Ln){ u64 back=(y-Ln)/m; y-=back*m; } // smallest multiple >= Ln
      nxt[v]=y;
    }
    // cofactor fix and candidate collection (tau(n+1) <= 4 needed for C<=4)
    u64 nc=0;
    for(u64 b=0;b<w;b+=1024){
      u64 be=b+1024; if(be>w) be=w; u64 m0=L+b;
      if(m0 < (1ull<<22)){
        for(u64 t=b;t<be;t++){ double full=log2((double)(L+t))*64.0; if(full-(double)a[t].l>32.0) a[t].t<<=1; }
      } else {
        double full=log2((double)m0)*64.0;
        for(u64 t=b;t<be;t++){ if(full-(double)a[t].l>32.0) a[t].t<<=1; }
      }
      for(u64 t=b;t<be;t++){ unsigned tv=a[t].t; if(tv>maxtau) maxtau=tv; if(t<nS && tv<=3) cand[nc++]=(uint32_t)t; }
    }
    for(u64 z=0;z<nc;z++){
      u64 t0=cand[z]; u64 n=L+t0-1; const cell*T=a+t0-1; // T[k].t = tau(n+k)
      int ok2=1,ok3=1; int k;
      for(k=1;k<=KMAX;k++){
        unsigned tv=T[k].t;
        if(tv>3u*k){ ok3=0; ok2=0; break; }
        if(ok2 && tv>2u*k) ok2=0;
        if(k<=JT){ surv3[k]++; if(ok2) surv2[k]++; }
      }
      if(ok3){ nsol3++; printf("SOL3 %llu\n",n); }
      if(ok2){ nsol2++; printf("SOL2 %llu\n",n); }
    }
  }
  printf("RANGE %llu %llu maxtau_in_window=%u levels=%d\n",N0,N1,maxtau,nlev);
  printf("SURV3"); for(int j=1;j<=JT;j++) printf(" %llu",surv3[j]); printf("\n");
  printf("SURV2"); for(int j=1;j<=JT;j++) printf(" %llu",surv2[j]); printf("\n");
  printf("NSOL3 %llu NSOL2 %llu\n",nsol3,nsol2);
  return 0;
}

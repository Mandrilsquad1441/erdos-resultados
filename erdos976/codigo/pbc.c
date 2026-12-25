/* pbc.c - Program B (degree 3 and 4): classify every m in [1,M] for
   f = x^3+2 (id 4) or x^4+1 (id 5) with explicit certificates:
     composite: a prime factor p<=997 of f(m) with f(m)!=p, or a Fermat witness 2^(N-1) != 1 (mod N);
     prime:     Lucas certificate: N-1 completely factored into primes q (themselves proven prime by
                trial division if q<2^32, else recursively by a Lucas certificate), and for each q a
                base a<=97 with a^(N-1)=1 and a^((N-1)/q)!=1 (mod N).
   No Miller-Rabin and no unproven primality test is used.  Output: uint32 list of prime m. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static int ID;
static u128 fv(u64 m){ u128 x=m; return ID==4? x*x*x+2 : x*x*x*x+1; }
/* ---- modular arithmetic mod n < 2^127 (Montgomery, R=2^128) ---- */
typedef struct { u128 n, np, one, r2; } MD;
static inline u128 mulhi128(u128 a,u128 b,u128*lo){
  u64 a0=(u64)a,a1=(u64)(a>>64),b0=(u64)b,b1=(u64)(b>>64);
  u128 t0=(u128)a0*b0, t1=(u128)a1*b0, t2=(u128)a0*b1, t3=(u128)a1*b1;
  u128 c=(t0>>64)+(t1&0xffffffffffffffffULL)+(t2&0xffffffffffffffffULL);
  *lo=(c<<64)+(t0&0xffffffffffffffffULL);
  return t3+(t1>>64)+(t2>>64)+(c>>64);
}
static inline u128 mred(const MD*D,u128 hi,u128 lo){
  u128 q=lo*D->np, l2; u128 h2=mulhi128(q,D->n,&l2);
  /* lo + l2 == 0 mod 2^128 ; carry iff lo != 0 */
  u128 r=hi+h2+(lo!=0);
  if(r>=D->n) r-=D->n;
  return r;
}
static inline u128 mm(const MD*D,u128 a,u128 b){ u128 lo; u128 hi=mulhi128(a,b,&lo); return mred(D,hi,lo); }
static void mdinit(MD*D,u128 n){
  D->n=n; u128 inv=1; /* inverse of n mod 2^128 by Hensel lifting bit by bit-ish (Newton) */
  for(int i=0;i<8;i++) inv=inv*(2-n*inv);     /* 1 correct bit for odd n -> 2^8 > 128 */
  D->np=(u128)0-inv;
  u128 r=((u128)0-n)%n;  D->one=r;            /* 2^128 mod n */
  u128 x=r; for(int i=0;i<128;i++){ x = (x>=n-x)? x-(n-x) : x+x; } D->r2=x;
}
static u128 mpow(const MD*D,u128 a,u128 e){ /* returns a^e mod n (normal form) */
  u128 am=mm(D,a%D->n,D->r2), x=D->one;
  int top=127; while(top>=0 && !((e>>top)&1)) top--;
  for(int i=top;i>=0;i--){ x=mm(D,x,x); if((e>>i)&1) x=mm(D,x,am); }
  return mred(D,0,x);
}
/* ---- small primes ---- */
static int SP[7000], nsp=0;   /* primes < 65536 */
static int isprime_td(u64 n){ if(n<2) return 0; for(int i=0;i<nsp;i++){ u64 p=SP[i]; if(p*p>n) return 1; if(n%p==0) return n==p; } return 1; }
/* ---- certified factorisation of n < 2^64 ---- */
static int lucas_proof(u128 N, u64 *qs, int nq);
static u64 gcd64(u64 a,u64 b){ while(b){u64 t=a%b;a=b;b=t;} return a; }
static u64 rho(u64 n){ /* Brent; n odd composite, returns nontrivial factor */
  for(u64 c=1;;c++){
    u64 y=2,x,g=1,q=1,ys=0; u64 r=1;
    do{ x=y; for(u64 i=0;i<r;i++) y=(u64)(((u128)y*y+c)%n);
        u64 k=0;
        do{ ys=y; for(u64 i=0;i<128 && i<r-k;i++){ y=(u64)(((u128)y*y+c)%n); u64 df=x>y?x-y:y-x; q=(u64)(((u128)q*df)%n);} g=gcd64(q,n); k+=128; }while(k<r && g==1);
        r*=2; }while(g==1);
    if(g==n){ do{ ys=(u64)(((u128)ys*ys+c)%n); u64 df=x>ys?x-ys:ys-x; g=gcd64(df,n);}while(g==1); }
    if(g!=n) return g;
  }
}
static int addq(u64*qs,int nq,u64 q){ for(int i=0;i<nq;i++) if(qs[i]==q) return nq; qs[nq]=q; return nq+1; }
static int is_proven_prime64(u64 n);
/* distinct prime factors of n (n>=1) appended to qs; returns new count, or -1 on failure */
static int factor64(u64 n,u64*qs,int nq){
  for(int i=0;i<nsp && n>1;i++){ u64 p=SP[i]; if(p*p>n) break; if(n%p==0){ nq=addq(qs,nq,p); while(n%p==0) n/=p; } if(i>170 && n>=((u64)1<<32)) break; }
  if(n==1) return nq;
  if(n<((u64)1<<32)){ /* trial division above was complete for n<2^32 unless we broke early */
    if(isprime_td(n)) return addq(qs,nq,n);
    /* still composite: finish by trial division */
    for(int i=0;i<nsp;i++){ u64 p=SP[i]; if(p*p>n) break; if(n%p==0){ nq=addq(qs,nq,p); while(n%p==0) n/=p; } }
    if(n>1) nq=addq(qs,nq,n);
    return nq;
  }
  if(is_proven_prime64(n)) return addq(qs,nq,n);
  u64 d=rho(n);
  nq=factor64(d,qs,nq); if(nq<0) return -1;
  return factor64(n/d,qs,nq);
}
static int is_proven_prime64(u64 n){ /* n >= 2^32: Fermat 2, then Lucas with n-1 factored */
  MD D; mdinit(&D,n);
  if(mpow(&D,2,n-1)!=1) return 0;
  u64 qs[64]; int nq=factor64(n-1,qs,0); if(nq<0) return 0;
  int r=lucas_proof(n,qs,nq);
  if(r==0){ fprintf(stderr,"note: %llu passes Fermat base 2 but another base shows it composite\n",n); }
  return r==1;
}
/* bases: the 168 primes below 1000 (SP[0..167]) */
/* returns 1 if proven prime, 0 if a Fermat witness shows composite, 2 if undecided */
static int lucas_proof(u128 N,u64*qs,int nq){
  MD D; mdinit(&D,N);
  int fermat_ok[168]={0};
  for(int j=0;j<nq;j++){
    int found=0;
    for(int t=0;t<168 && !found;t++){ u128 a=SP[t];
      if(!fermat_ok[t]){ if(mpow(&D,a,N-1)!=1) return 0; fermat_ok[t]=1; }
      if(mpow(&D,a,(N-1)/qs[j])!=1) found=1; }
    if(!found) return 2;
  }
  return 1;
}
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage: pbc id M out\n");return 1;}
  ID=atoi(argv[1]); u64 M=strtoull(argv[2],0,10);
  for(int i=2;i<65536;i++){ int ok=1; for(int j=0;j<nsp && SP[j]*SP[j]<=i;j++) if(i%SP[j]==0){ok=0;break;} if(ok) SP[nsp++]=i; }
  FILE*fo=fopen(argv[3],"wb");
  u64 nprime=0,ncomp_tf=0,ncomp_fermat=0,nund=0;
  for(u64 m=1;m<=M;m++){
    u128 N=fv(m); int st=-1;
    if(N<((u128)1<<32)){ st=isprime_td((u64)N); if(!st) ncomp_tf++; }
    else{
      for(int i=0;i<168;i++){ if(N%(u128)SP[i]==0){ st=0; ncomp_tf++; break; } }  /* primes <= 997 */
      if(st<0){
        MD D; mdinit(&D,N);
        if(mpow(&D,2,N-1)!=1){ st=0; ncomp_fermat++; }
        else{
          u64 qs[128]; int nq=0;
          if(ID==4){ nq=factor64(m+1,qs,0); nq=factor64((u64)((u128)m*m-m+1),qs,nq); }
          else      { nq=factor64(m,qs,0); }
          /* sanity: product of prime powers must reproduce N-1 */
          u128 R=N-1; for(int j=0;j<nq;j++) while(R%qs[j]==0) R/=qs[j];
          if(R!=1){ fprintf(stderr,"factorisation of N-1 incomplete at m=%llu\n",m); return 5; }
          int r=lucas_proof(N,qs,nq);
          if(r==1) st=1; else if(r==0){ st=0; ncomp_fermat++; } else { st=0; nund++; fprintf(stderr,"UNDECIDED m=%llu\n",m); }
        }
      }
    }
    if(st==1){ uint32_t w=(uint32_t)m; fwrite(&w,4,1,fo); nprime++; }
  }
  fclose(fo);
  printf("id=%d M=%llu proven_primes=%llu composite_by_factor=%llu composite_by_fermat=%llu undecided=%llu\n",ID,M,nprime,ncomp_tf,ncomp_fermat,nund);
  return nund?6:0;
}

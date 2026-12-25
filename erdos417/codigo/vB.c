/* Method B (written separately from vA.c): single thread, no atomics.
   phi(n) = prod (p-1) p^(e-1) built from the factorisation found by a segmented sieve.
   Byte-addressed bitmaps.  Vb: values v<=X hit by phi(n), n<=N.  Pb: values hit by n<=current.
   J (if X<=4e9): J[n]=1 iff phi(n) is a value not attained by any m<n, so V'(x)=sum_{n<=x} J[n].
   Then a sweep over every integer x<=X gives V(x), V'(x) and exact extremes of V/V' per decade.
   usage: vB X N   (V reported only if N >= floor(X*R(X)) checked by the caller) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128; typedef uint8_t u8;
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
#define SEG (1u<<18)
int main(int c,char**v){ u64 X=strtoull(v[1],0,10), N=strtoull(v[2],0,10); int wantJ = X<=10000000000ull;
  u8 *Vb=calloc(X/8+1,1), *Pb=calloc(X/8+1,1), *J= wantJ? calloc(X/8+1,1):0;
  if(!Vb||!Pb||(wantJ&&!J)){fprintf(stderr,"oom\n");return 1;}
  u64 L=1; while((L+1)*(L+1)<=N) L++;              /* L = floor(sqrt N) */
  u8*comp=calloc(L+2,1); u64*P=malloc(8*(L+2)); u64 np=0;
  for(u64 i=2;i<=L;i++){ if(!comp[i]){P[np++]=i; for(u64 j=i*i;j<=L;j+=i) comp[j]=1;} }
  u64 *ph=malloc(8*SEG), *rm=malloc(8*SEG); u64 newcnt=0; double t0=now();
  u64 nextgrid=10; 
  for(u64 lo=1; lo<=N; lo+=SEG){ u64 hi=lo+SEG-1; if(hi>N) hi=N; u64 len=hi-lo+1;
    for(u64 i=0;i<len;i++){ph[i]=1; rm[i]=lo+i;}
    for(u64 j=0;j<np && P[j]*P[j]<=hi; j++){ u64 p=P[j]; u64 st=lo%p? lo+(p-lo%p): lo;
      for(u64 m=st;m<=hi;m+=p){ u64 i=m-lo, r=rm[i]/p, f=p-1; while(r%p==0){r/=p; f*=p;} rm[i]=r; ph[i]*=f; } }
    for(u64 i=0;i<len;i++){ if(rm[i]>1) ph[i]*=rm[i]-1; u64 n=lo+i, w=ph[i];
      if(w<=X){ Vb[w>>3]|=(u8)(1u<<(w&7));
        if(n<=X){ u8 b=(u8)(1u<<(w&7)); if(!(Pb[w>>3]&b)){ Pb[w>>3]|=b; newcnt++; if(wantJ) J[n>>3]|=(u8)(1u<<(n&7)); } } }
      if(n<=X && (n==nextgrid || n==X)){ printf("Vp %llu %llu t=%.1f\n",(unsigned long long)n,(unsigned long long)newcnt,now()-t0); fflush(stdout);
        nextgrid = (nextgrid%10==0 && (nextgrid/10)%1==0) ? nextgrid : nextgrid; 
        { u64 d=1; while(d*10<=nextgrid) d*=10; u64 m=nextgrid/d; nextgrid = (m==1)? 2*d : (m==2)? 5*d : 10*d; } }
    } }
  printf("sieve done t=%.1f\n",now()-t0);
  /* sweep */
  u64 Vx=0, Vpx=0; u64 dec_lo=1;
  u64 bn=0,bd=1,bx=0, sn=1,sd=0,sx=0; /* max = bn/bd at bx, min = sn/sd at sx (sd=0 means +inf) */
  for(u64 x=1;x<=X;x++){ if(Vb[x>>3]&(1u<<(x&7))) Vx++; if(wantJ && (J[x>>3]&(1u<<(x&7)))) Vpx++;
    if(!wantJ) continue;
    if(x>=dec_lo){ if((u128)Vx*bd > (u128)bn*Vpx){bn=Vx;bd=Vpx;bx=x;} if(sd==0 || (u128)Vx*sd < (u128)sn*Vpx){sn=Vx;sd=Vpx;sx=x;} }
    if(x==dec_lo*10 || x==X){ printf("range [%llu,%llu]: min %llu/%llu at %llu ; max %llu/%llu at %llu\n",(unsigned long long)dec_lo,(unsigned long long)x,
        (unsigned long long)sn,(unsigned long long)sd,(unsigned long long)sx,(unsigned long long)bn,(unsigned long long)bd,(unsigned long long)bx);
      dec_lo=x; bn=Vx;bd=Vpx;bx=x; sn=Vx;sd=Vpx;sx=x; }
    { u64 d=1; while(d*10<=x) d*=10; if(x==d||x==2*d||x==5*d) printf("grid %llu V=%llu Vp=%llu\n",(unsigned long long)x,(unsigned long long)Vx,(unsigned long long)Vpx); } }
  if(!wantJ){ for(u64 g=10; g<=X; ){ u64 cnt=0; for(u64 x=1;x<=g;x++) if(Vb[x>>3]&(1u<<(x&7))) cnt++; printf("Vgrid %llu %llu\n",(unsigned long long)g,(unsigned long long)cnt); g*=10; } }
  printf("total t=%.1f\n",now()-t0); return 0; }

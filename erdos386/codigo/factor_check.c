/* Independent #386 check: for 2<=k<=32, 2k<=n<=N, is C(n,k) a product of consecutive primes?
   Necessary test: P=lpf of window n-k+1..n, Q=prevprime(P); need Q | some n-i (n mod Q < k) unless Q<=k.
   Survivors get an exact full factorization check. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64; typedef uint32_t u32;
static u64 *bits; static u64 NB;
static int isprime(u64 x){ if(x==2) return 1; if(x<3||!(x&1)) return 0; u64 j=x>>1; return bits[j>>6]>>(j&63)&1; }
static u32 prevprime(u64 x){ if(x<=2) return 0; if(x==3) return 2; u64 y=x-1; if(!(y&1)) y--; u64 j=y>>1; long w=(long)(j>>6); int b=j&63;
  u64 m=bits[w] & (b==63? ~0ULL : ((1ULL<<(b+1))-1)); while(!m){ if(--w<0) return 2; m=bits[w]; } return (u32)(2*((u64)w*64+63-__builtin_clzll(m))+1); }
static u32 sp[20000]; static int nsp;
static long cand[33], sol[33];
static void full(u64 n,int k){ u64 ps[400]; int es[400]; int np=0;
  for(int i=0;i<k;i++){ u64 x=n-i; for(int t=0;t<nsp && (u64)sp[t]*sp[t]<=x;t++){ u64 p=sp[t]; if(x%p==0){ int e=0; while(x%p==0){x/=p;e++;} int f=-1; for(int q=0;q<np;q++) if(ps[q]==p){f=q;break;} if(f<0){ps[np]=p;es[np]=0;f=np++;} es[f]+=e; } }
    if(x>1){ int f=-1; for(int q=0;q<np;q++) if(ps[q]==x){f=q;break;} if(f<0){ps[np]=x;es[np]=0;f=np++;} es[f]+=1; } }
  for(int q=0;q<np;q++){ u64 p=ps[q]; int v=0; for(u64 pk=p; pk<=(u64)k; pk*=p) v+=k/pk; es[q]-=v; if(es[q]<0||es[q]>1) return; }
  u64 r[400]; int nr=0; for(int q=0;q<np;q++) if(es[q]==1) r[nr++]=ps[q];
  for(int a=1;a<nr;a++){ u64 t=r[a]; int b=a-1; while(b>=0&&r[b]>t){r[b+1]=r[b];b--;} r[b+1]=t; }
  if(nr<1) return; for(int a=1;a<nr;a++) if(prevprime(r[a])!=r[a-1]) return;
  sol[k]++; printf("SOLUTION n=%llu k=%d :",(unsigned long long)n,k); for(int a=0;a<nr;a++) printf(" %llu",(unsigned long long)r[a]); printf("\n"); fflush(stdout); }
int main(int argc,char**argv){ u64 N=strtoull(argv[1],0,10); int K=32;
  NB=(N/2)/64+2; bits=malloc(NB*8); memset(bits,0xff,NB*8); bits[0]&=~1ULL; /* 1 not prime */
  for(u64 p=3;p*p<=2*NB*64;p+=2) if(bits[(p>>1)>>6]>>((p>>1)&63)&1) for(u64 m=p*p;(m>>1)<NB*64;m+=2*p){u64 j=m>>1; bits[j>>6]&=~(1ULL<<(j&63));}
  for(u64 p=2;p*p<=N+64;p++) if(isprime(p)) sp[nsp++]=(u32)p;
  const u64 S=1<<22; u32 *rem=malloc(4*(S+64)), *lpf=malloc(4*(S+64)), *pp=malloc(4*(S+64)); double *lg=malloc(8*(S+64)); double lkf[40]; lkf[0]=0; for(int k=1;k<40;k++) lkf[k]=lkf[k-1]+log((double)k);
  for(u64 A0=1; A0<=N; A0+=S){ u64 A=(A0>K? A0-K : 1), B=A0+S; if(B>N+1) B=N+1; u64 L=B-A;
    for(u64 i=0;i<L;i++){rem[i]=(u32)(A+i); lpf[i]=1;}
    for(int t=0;t<nsp;t++){ u64 p=sp[t]; if(p*p>B) break; u64 s=((A+p-1)/p)*p; for(u64 m=s;m<B;m+=p){ u64 i=m-A; while(rem[i]%p==0) rem[i]/=p; lpf[i]=(u32)p; } }
    for(u64 i=0;i<L;i++){ if(rem[i]>1) lpf[i]=rem[i]; pp[i]=prevprime(lpf[i]); lg[i]=log((double)(A+i)); }
    for(u64 n=A0;n<B;n++){ u64 i0=n-A; u32 P=0,Q=0; double tgt=0;
      for(int k=1;k<=K;k++){ if((u64)k>n) break; u64 ii=i0-(k-1); if(n-(k-1)<A) break; if(lpf[ii]>P){P=lpf[ii];Q=pp[ii];}
        tgt+=lg[ii]; if(k>=2 && n>=(u64)(2*k)){ double T=tgt-lkf[k]; double s=0; u32 q=P; int go=0;
          while(1){ if(q<=(u32)k){go=1;break;} if((u32)(n%q)>=(u32)k) break; s+=log((double)q); if(fabs(s-T)<0.5){go=1;break;} if(s>T+0.5) break; q=prevprime(q); }
          if(go){ cand[k]++; full(n,k);} } } } }
  long tc=0; for(int k=2;k<=K;k++) tc+=cand[k]; printf("N=%llu done. survivors of the prevprime test: %ld; solutions per k:",(unsigned long long)N,tc);
  for(int k=2;k<=K;k++) if(sol[k]) printf(" k%d:%ld",k,sol[k]); printf("\n"); return 0; }

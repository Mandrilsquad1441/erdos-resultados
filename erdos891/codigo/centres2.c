// centres2.c -- Program S2 (sparse part, independent re-implementation of S1).
// Differences from centres.c: centres are enumerated with an odometer over
// exponent vectors and R is recomputed from scratch; every candidate value
// V = R +- d is trial-divided by ALL primes <= B (no use of the fact that the
// primes <= p_k dividing V are exactly those dividing d); a witness is accepted
// when (#distinct primes <= B dividing V) + [cofactor > 1] >= k+1.
// Prints the same order-independent hash of (R, d_right, d_left) as S1.
// Usage: ./centres2 k Rlo Rhi B
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u128 parse128(const char*s){ u128 v=0; while(*s){ if(*s>='0'&&*s<='9') v=v*10+(*s-'0'); s++;} return v; }
static void print128(FILE*f,u128 v){ char b[64]; int i=63; b[i]=0; if(v==0){fputc('0',f);return;} while(v){ b[--i]='0'+(int)(v%10); v/=10;} fputs(b+i,f); }
static int np; static u64 pr[4000]; static u64 two64mod[4000];
static int K;
// omega lower bound test: returns 1 if omega(V) >= K+1 is certified
static int witness(u128 V){
  int cnt=0; u64 hi=(u64)(V>>64), lo=(u64)V;
  for(int i=0;i<np;i++){
    u64 p=pr[i];
    u64 r = (u64)((((u128)(hi%p))*two64mod[i] + (lo%p)) % p);
    if(r==0){ cnt++; if(cnt>=K+1) return 1;
      do { V/=p; hi=(u64)(V>>64); lo=(u64)V; } while( (u64)((((u128)(hi%p))*two64mod[i] + (lo%p)) % p)==0 );
    }
  }
  if(V>1) cnt++;
  return cnt>=K+1;
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage\n");return 1;}
  K=atoi(argv[1]); u128 Rlo=parse128(argv[2]), Rhi=parse128(argv[3]); int B=atoi(argv[4]);
  // all primes <= B by trial division
  np=0; for(u64 x=2;x<=(u64)B;x++){ int ip=1; for(u64 d=2;d*d<=x;d++) if(x%d==0){ip=0;break;} if(ip){ pr[np]=x; two64mod[np]=(u64)(((u128)1<<64)%x); np++; } }
  u64 sp[16]; for(int i=0;i<K;i++) sp[i]=pr[i];
  u64 P=1; for(int i=0;i<K;i++) P*=sp[i];
  // candidate set: all d in [1,P/2] with at least K-1 of p_1..p_K dividing d, built by testing multiples of P/p_K .. generically
  // (every such d is a multiple of P/p_i for some i); collect, sort, dedupe
  u64 *cand=malloc(sizeof(u64)*4000); int nc=0;
  for(int i=0;i<K;i++){ u64 b=P/sp[i]; for(u64 m=b;m<=P/2;m+=b){ int c=0; for(int t=0;t<K;t++) if(m%sp[t]==0) c++; if(c>=K-1) cand[nc++]=m; } }
  for(int a=0;a<nc;a++) for(int b=a+1;b<nc;b++) if(cand[b]<cand[a]){u64 t=cand[a];cand[a]=cand[b];cand[b]=t;}
  int w=0; for(int a=0;a<nc;a++) if(w==0||cand[a]!=cand[w-1]) cand[w++]=cand[a]; nc=w;
  fprintf(stderr,"S2 k=%d P=%llu primes<=B: %d candidates/side %d\n",K,P,np,nc);
  int e[16]; for(int i=0;i<K;i++) e[i]=0;
  u64 ncent=0,nfail=0,hashc=1469598103934665603ULL;
  while(1){
    // compute R = P * prod sp[i]^e[i]
    u128 R=P; int over=0;
    for(int i=0;i<K && !over;i++) for(int t=0;t<e[i];t++){ if(R > Rhi/sp[i]){over=1;break;} R*=sp[i]; }
    if(!over && R<=Rhi){
      if(R>=Rlo){
        ncent++; u64 dr=0,dl=0; int okR=0,okL=0;
        for(int c=0;c<nc;c++) if(witness(R+cand[c])){ okR=1; dr=cand[c]; break; }
        for(int c=0;c<nc;c++) if(witness(R-cand[c])){ okL=1; dl=cand[c]; break; }
        if(!(okR&&okL)){ nfail++; printf("FAIL "); print128(stdout,R); printf(" okR=%d okL=%d\n",okR,okL); dr=okR?dr:0; dl=okL?dl:0; }
        u64 x=(u64)R ^ (dr*0x9E3779B97F4A7C15ULL) ^ (dl*0xC2B2AE3D27D4EB4FULL); x^=x>>31; x*=0xBF58476D1CE4E5B9ULL; x^=x>>29;
        hashc+=x;
      }
      e[K-1]++; // advance last coordinate
    } else {
      // overflow: reset this coordinate chain: find the last nonzero coordinate from the end, zero it, increment previous
      int i=K-1; while(i>=0 && e[i]==0) i--; if(i<=0){ if(i<0) break; /* i==0 */ }
      if(i==0){ e[0]=0; break; }
      e[i]=0; e[i-1]++;
    }
  }
  printf("SUMMARY S2 k=%d Rlo=",K); print128(stdout,Rlo); printf(" Rhi="); print128(stdout,Rhi);
  printf(" B=%d centres=%llu fails=%llu hash=%016llx\n",B,ncent,nfail,hashc);
  return 0;
}

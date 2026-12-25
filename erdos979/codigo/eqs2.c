// eqs2.c: independent second program. Values <= X that are sums of j k-th powers
// of primes in >= 2 ways (multisets; distinct=1 -> strictly increasing primes).
// Method: split each sorted tuple into A = jA smallest, B = jB largest primes;
// A-list sorted by sum; each B keeps a cursor into the A-list; value windows
// [L,L+W) are filled by advancing all cursors; window sums sorted (radix) and
// repeated values reported.  Usage: eqs2 j k X distinct cap
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int J,K,DIST,JA,JB,NP; static u128 X,*P;
typedef struct { u128 s; int ext; } T; // ext = max index (A) or min index (B)
static T *A,*Bl; static size_t nA,nB,capA,capB;
static void pr128(u128 v,char*o){char t[64];int n=0;if(v==0){strcpy(o,"0");return;}while(v){t[n++]='0'+(int)(v%10);v/=10;}for(int i=0;i<n;i++)o[i]=t[n-1-i];o[n]=0;}
static u128 parse128(const char*s){const char*e=strchr(s,'e'); u128 m=0; if(e){for(const char*c=s;c<e;c++) m=m*10+(*c-'0'); int ex=atoi(e+1); while(ex--) m*=10; return m;} for(;*s;s++) m=m*10+(*s-'0'); return m;}
static int ix[16];
static void genA(int t,int start,u128 s){ if(t==JA){ if(nA==capA){capA=capA?2*capA:1024;A=realloc(A,capA*sizeof(T));} A[nA].s=s; A[nA].ext=ix[t-1]; nA++; return;}
 for(int i=start;i<NP;i++){ if(s+P[i]>X) break; ix[t]=i; genA(t+1,DIST?i+1:i,s+P[i]); } }
static u128 minA;
static void genB(int t,int start,u128 s){ if(t==JB){ if(s+minA>X) return; if(nB==capB){capB=capB?2*capB:1024;Bl=realloc(Bl,capB*sizeof(T));} Bl[nB].s=s; Bl[nB].ext=ix[0]; nB++; return;}
 for(int i=start;i<NP;i++){ if(s+P[i]+minA>X) break; ix[t]=i; genB(t+1,DIST?i+1:i,s+P[i]); } }
static int cmpT(const void*a,const void*b){ const T*x=a,*y=b; return x->s<y->s?-1:(x->s>y->s?1:0); }
static void rsort(uint64_t*a,uint64_t*b,size_t n,int bits){ size_t c[65536];
 int passes=(bits+15)/16; for(int p=0;p<passes;p++){ int sh=16*p; memset(c,0,sizeof c); for(size_t i=0;i<n;i++) c[(a[i]>>sh)&0xffff]++;
  size_t s=0; for(int d=0;d<65536;d++){size_t x=c[d];c[d]=s;s+=x;} for(size_t i=0;i<n;i++) b[c[(a[i]>>sh)&0xffff]++]=a[i]; uint64_t*t=a;a=b;b=t; }
 if(passes&1) memcpy(b,a,n*8); }
int main(int argc,char**argv){
 J=atoi(argv[1]);K=atoi(argv[2]);X=parse128(argv[3]);DIST=atoi(argv[4]); size_t cap=(size_t)atoll(argv[5]);
 JA=J/2; JB=J-JA; if(JA==0){fprintf(stderr,"j>=2\n");return 1;}
 int Bp=2; while(1){ u128 v=1; for(int e=0;e<K;e++) v*=(u128)(Bp+1); if(v>X) break; Bp++; }
 char*sv=calloc(Bp+1,1); P=malloc(sizeof(u128)*(Bp+1)); NP=0;
 for(int i=2;i<=Bp;i++) if(!sv[i]){ for(long q=(long)i*i;q<=Bp;q+=i) sv[q]=1; u128 v=1; for(int e=0;e<K;e++) v*=i; P[NP++]=v; }
 minA=0; for(int t=0;t<JA;t++) minA+= DIST? P[t] : P[0];
 genA(0,0,0); qsort(A,nA,sizeof(T),cmpT);
 genB(0,0,0); qsort(Bl,nB,sizeof(T),cmpT);
 char o[64]; pr128(X,o); printf("eqs2 j=%d k=%d X=%s distinct=%d primes=%d nA=%zu nB=%zu\n",J,K,o,DIST,NP,nA,nB);
 uint32_t *cur=calloc(nB,4); uint32_t *snap=malloc(nB*4);
 uint64_t *buf=malloc(cap*8),*tmp=malloc(cap*8);
 size_t firstB=0; // B before firstB are finished
 size_t total=0,nrep=0,mult[32]={0}; int printed=0;
 u128 L=0, W=((u128)1)<<20;
 while(L<=X){
  u128 Hh=L+W; if(Hh>X+1) Hh=X+1;
  // active B: index b with Bl[b].s + A[0].s < Hh
  size_t endB=firstB; while(endB<nB && Bl[endB].s + A[0].s < Hh) endB++;
  memcpy(snap+firstB,cur+firstB,(endB-firstB)*4);
  size_t n=0; int over=0;
  for(size_t b=firstB;b<endB && !over;b++){
    u128 sb=Bl[b].s; int mn=Bl[b].ext; uint32_t c=cur[b];
    while(c<nA && A[c].s+sb<Hh){ if(DIST? (A[c].ext<mn):(A[c].ext<=mn)){ if(n==cap){over=1;break;} buf[n++]=(uint64_t)(A[c].s+sb-L);} c++; }
    cur[b]=c;
  }
  if(over){ memcpy(cur+firstB,snap+firstB,(endB-firstB)*4); W/=2; continue; }
  // advance firstB past finished B (cursor at end or next A exceeds X)
  while(firstB<endB && (cur[firstB]>=nA || A[cur[firstB]].s+Bl[firstB].s>X)) firstB++;
  total+=n;
  int bits=0; u128 w=Hh-L; while(w>0){bits++; w>>=1;}
  rsort(buf,tmp,n,bits);
  for(size_t i=0;i<n;){ size_t r=i+1; while(r<n&&buf[r]==buf[i]) r++; if(r-i>=2){ nrep++; size_t m=r-i; if(m>31)m=31; mult[m]++; if(printed<200||m>=3){ pr128(L+buf[i],o); printf("DUP %s mult=%zu\n",o,r-i); printed++; } } i=r; }
  if(Hh>X) break;
  L=Hh; if(n<cap/4 && W < (((u128)1)<<62)) W*=2;
 }
 printf("total_tuples=%zu repeated_values=%zu\n",total,nrep);
 for(int m=2;m<32;m++) if(mult[m]) printf("mult %d: %zu\n",m,mult[m]);
 return 0;
}

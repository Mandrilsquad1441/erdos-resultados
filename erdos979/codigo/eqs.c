// eqs.c: values <= X that are sums of j k-th powers of primes in >= 2 ways.
// Usage: eqs j k X [distinct(0/1)] [cap]
// Window method: for each value window [L,H), enumerate all nondecreasing (or
// strictly increasing if distinct) j-tuples of prime indices with sum in [L,H),
// store sum-L as u64, sort, report repeated values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int J,K,DIST; static u128 X;
static u128 *P; static int NP;
static uint64_t *buf; static size_t nbuf, cap;
static u128 L,H; static int idx[64];
static long double cntpairs;
static void pr128(u128 v,char*o){char t[64];int n=0;if(v==0){strcpy(o,"0");return;}while(v){t[n++]='0'+(int)(v%10);v/=10;}for(int i=0;i<n;i++)o[i]=t[n-1-i];o[n]=0;}
static u128 parse128(const char*s){u128 v=0;
 // allow forms like 1e18
 const char*e=strchr(s,'e'); if(e){ u128 m=0; for(const char*c=s;c<e;c++) m=m*10+(*c-'0'); int ex=atoi(e+1); while(ex--) m*=10; return m;}
 for(;*s;s++) v=v*10+(*s-'0'); return v;}
static int lb(u128 v,int from){ // first index i>=from with P[i]>=v
 int lo=from,hi=NP; while(lo<hi){int m=(lo+hi)/2; if(P[m]<v) lo=m+1; else hi=m;} return lo;}
static size_t count_only; static int counting;
static void rec(int t,int start,u128 s){
 // t = number of terms already chosen
 int rem=J-t;
 if(rem==1){
   u128 need = (L>s)? L-s : 0;
   int a=lb(need,start); int b=lb(H-s,start);
   if(b>a){ if(counting) count_only+=b-a; else { for(int i=a;i<b;i++) buf[nbuf++]=(uint64_t)(s+P[i]-L);} }
   return;
 }
 for(int i=start;i<NP;i++){
   u128 mn = s + (u128)rem*P[i];
   if(mn>=H) break;
   // max possible with this i: s+P[i]+(rem-1)*P[NP-1]
   if(s+P[i]+(u128)(rem-1)*P[NP-1] < L) continue;
   rec(t+1, DIST? i+1 : i, s+P[i]);
 }
}
static void rsort(uint64_t*a,size_t n){
 uint64_t*b=malloc(n*8); size_t c[65536];
 for(int sh=0;sh<64;sh+=16){ memset(c,0,sizeof c); for(size_t i=0;i<n;i++) c[(a[i]>>sh)&0xffff]++;
  size_t s=0; for(int d=0;d<65536;d++){size_t x=c[d];c[d]=s;s+=x;}
  for(size_t i=0;i<n;i++) b[c[(a[i]>>sh)&0xffff]++]=a[i];
  uint64_t*t=a;a=b;b=t; }
 // after 4 passes data back in original a
 free(b);
}
int main(int argc,char**argv){
 if(argc<4){fprintf(stderr,"usage\n");return 1;}
 J=atoi(argv[1]);K=atoi(argv[2]);X=parse128(argv[3]);DIST=argc>4?atoi(argv[4]):0; cap=argc>5?(size_t)atoll(argv[5]):(size_t)60000000;
 // primes up to B with B^k <= X
 int B=2; while(1){ u128 v=1; for(int e=0;e<K;e++) v*= (u128)(B+1); if(v> X) break; B++; }
 char *sv=calloc(B+1,1); P=malloc(sizeof(u128)*(B+1)); NP=0;
 for(int i=2;i<=B;i++) if(!sv[i]){ for(long q=(long)i*i;q<=B;q+=i) sv[q]=1; u128 v=1; for(int e=0;e<K;e++) v*=i; P[NP++]=v; }
 char o[64],o2[64]; pr128(X,o);
 printf("j=%d k=%d X=%s distinct=%d primes<=%d count=%d\n",J,K,o,DIST,B,NP);
 buf=malloc(cap*8);
 u128 W = X/1024+1; L=0; size_t total=0, ndup=0, nmult[16]={0};
 int printed=0;
 while(L<=X){
   // choose window size
   while(1){ H=L+W; if(H>X+1) H=X+1; if(H-L> ((u128)1<<63)) { W/=2; continue;} counting=1; count_only=0; rec(0,0,0); if(count_only<=cap) break; W/=2; }
   counting=0; nbuf=0; rec(0,0,0); total+=nbuf;
   rsort(buf,nbuf);
   for(size_t i=0;i+1<nbuf;){ size_t r=i+1; while(r<nbuf&&buf[r]==buf[i]) r++; if(r-i>=2){ ndup++; int m=r-i; if(m>15)m=15; nmult[m]++; if(printed<200 || m>=3){ pr128(L+buf[i],o); printf("DUP %s mult=%zu\n",o,r-i); printed++; } } i=r; }
   if(H>X) break;
   L=H; if(count_only < cap/4) W*=2;
 }
 printf("total_tuples=%zu repeated_values=%zu\n",total,ndup);
 for(int m=2;m<16;m++) if(nmult[m]) printf("mult %d: %zu\n",m,nmult[m]);
 return 0;
}

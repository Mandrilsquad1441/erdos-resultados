// m322.c -- coordinator's independent census for Erdos #322 (k = 4): for every n in [lo, hi),
//   u(n) = #{1<=a<=b<=c<=d : a^4+b^4+c^4+d^4 = n}   and   r(n) = #{ordered (a,b,c,d) >= 1}.
// Method (no canonical ordering rule): with pair sums s = x^4+y^4 (x<=y) taken as a sorted list of
// distinct values with weights w(s) = number of such pairs, compute by convolution
//   V(n) = #{unordered pairs {p,q} of unordered pairs with P(p)+P(q) = n}.
// A 4-multiset splits into 3, 2, 2, 1, 1 distinct pair-partitions for the types abcd, xxyz, xxyy, xxxy, xxxx.
// With the sparse counts F(n) = #{(x,{y,z}) : 2x^4+y^4+z^4 = n}, A2 = #{x<y : 2x^4+2y^4 = n},
// A1 = #{x!=y : 3x^4+y^4 = n}, A0 = [n = 4x^4] one gets
//   3u = V + F - A2 + A1 + A0,  u_xxyz = F - 2A2 - A1 - A0,  u_abcd = u - u_xxyz - A2 - A1 - A0,
//   r  = 24 u_abcd + 12 u_xxyz + 6 A2 + 4 A1 + A0.
// Divisibility by 3 and nonnegativity are checked at every n (the program aborts otherwise).
// Usage: m322 X lo hi out [dump]   (n <= X is the global bound used for the pair list; [lo,hi) the range here)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef uint32_t u32;
#define LW 26
#define W (1u<<LW)
#define MAXU 128
#define MAXR 4096
static u64 *S; static unsigned char *Wt; static long m;
static u64 p4[4000]; static int N;
static int cmpu64(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b;return x<y?-1:x>y;}
static long lb(const u64*A,long len,u64 key){long lo=0,hi=len;while(lo<hi){long mid=(lo+hi)/2;if(A[mid]<key)lo=mid+1;else hi=mid;}return lo;}
typedef struct {u32 off; u32 tw;} Ent;       // tw = type<<8 | weight ; type 0=F,1=A2,2=A1,3=A0
static Ent *E,*E2; static long ne, cap;
static void push(u32 off,u32 type,u32 w){ if(ne==cap){cap=cap?2*cap:1<<16;E=realloc(E,cap*sizeof(Ent));E2=realloc(E2,cap*sizeof(Ent));} E[ne].off=off;E[ne].tw=(type<<8)|w;ne++; }
static void radix(void){ // sort E by off (26 bits) in two passes of 13 bits
  static long c[8193];
  for(int pass=0;pass<2;pass++){ int sh=pass*13; memset(c,0,sizeof c);
    for(long i=0;i<ne;i++) c[((E[i].off>>sh)&8191)+1]++;
    for(int b=0;b<8192;b++) c[b+1]+=c[b];
    for(long i=0;i<ne;i++) E2[c[(E[i].off>>sh)&8191]++]=E[i];
    Ent*t=E;E=E2;E2=t; } }
static u64 pw10[16];
static u64 sumU[16], sumR[16], cnt[16], histU[16][MAXU], histR[16][MAXR];
static u64 firstU[MAXU], firstR[MAXR];
static FILE *big,*dump;
static int bucketOf(u64 n){int k=0; while(n>pw10[k]) k++; return k;}   // smallest k with n <= 10^k
static inline void rec(u64 n,int k,unsigned u,unsigned r){
  if(u>=MAXU||r>=MAXR){fprintf(stderr,"too large u=%u r=%u at %llu\n",u,r,(unsigned long long)n);exit(2);}
  sumU[k]+=u; sumR[k]+=r; cnt[k]++; histU[k][u]++; histR[k][r]++;
  if(!firstU[u]||n<firstU[u]) firstU[u]=n;
  if(!firstR[r]||n<firstR[r]) firstR[r]=n;
  if(u>=17) fprintf(big,"BIG %llu %u %u\n",(unsigned long long)n,u,r);
  if(dump) fprintf(dump,"%llu %u %u\n",(unsigned long long)n,u,r);
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: m322 X lo hi out [dump]\n");return 1;}
  u64 X=strtoull(argv[1],0,10), lo=strtoull(argv[2],0,10), hi=strtoull(argv[3],0,10);
  big=fopen(argv[4],"w"); dump = argc>5? fopen(argv[5],"w") : NULL;
  pw10[0]=1; for(int k=1;k<16;k++) pw10[k]=pw10[k-1]*10;
  N=0; while(1){ u64 t=(u64)(N+1); t=t*t*t*t; if(t>X) break; N++; p4[N]=t; }
  // pair sums x<=y with sum <= X
  long np=0; u64 *P=malloc(sizeof(u64)*(size_t)N*(N+1)/2+8);
  for(int x=1;x<=N;x++) for(int y=x;y<=N;y++){ u64 s=p4[x]+p4[y]; if(s>X) break; P[np++]=s; }
  qsort(P,np,sizeof(u64),cmpu64);
  S=malloc(np*sizeof(u64)); Wt=malloc(np); m=0;
  for(long i=0;i<np;){ long j=i; while(j<np&&P[j]==P[i]) j++; if(j-i>200){fprintf(stderr,"weight\n");return 2;} S[m]=P[i]; Wt[m]=(unsigned char)(j-i); m++; i=j; }
  // A2: 2x^4+2y^4 with x<y ; A1: 3x^4+y^4 with x != y ; both sorted
  long nA2=0,nA1=0; u64 *A2L=malloc(sizeof(u64)*(size_t)N*N/2+8), *A1L=malloc(sizeof(u64)*(size_t)N*N+8);
  for(int x=1;x<=N;x++) for(int y=x+1;y<=N;y++){ u64 s=2*(p4[x]+p4[y]); if(s>X) break; A2L[nA2++]=s; }
  for(int x=1;x<=N;x++) for(int y=1;y<=N;y++){ if(y==x) continue; u64 s=3*p4[x]+p4[y]; if(s>X) break; A1L[nA1++]=s; }
  qsort(A2L,nA2,sizeof(u64),cmpu64); qsort(A1L,nA1,sizeof(u64),cmpu64);
  // pointers at lo
  long *ptr=malloc(m*sizeof(long)), *fptr=malloc((N+1)*sizeof(long));
  for(long i=0;i<m;i++){ long j = lo>S[i]? lb(S,m,lo-S[i]) : 0; ptr[i]= j<i? i : j; }
  for(int x=1;x<=N;x++){ u64 b=2*p4[x]; fptr[x]= lo>b? lb(S,m,lo-b) : 0; }
  long pA2=lb(A2L,nA2,lo), pA1=lb(A1L,nA1,lo); int pA0=1; while(pA0<=N && 4*p4[pA0]<lo) pA0++;
  unsigned char *V=calloc(W,1);
  u64 incTotal=0;
  for(u64 L=lo; L<hi; L+=W){
    u64 Le=L+W; if(Le>hi) Le=hi;
    u64 added=0;
    for(long i=0;i<m && 2*S[i]<Le;i++){
      long j=ptr[i]; u64 si=S[i]; unsigned wi=Wt[i]; u64 lim=Le-si;
      while(j<m && S[j]<lim){ unsigned w = (j==i)? wi*(wi+1)/2 : wi*Wt[j]; V[si+S[j]-L]+=(unsigned char)w; added+=w; j++; }
      ptr[i]=j;
    }
    incTotal+=added;
    ne=0;
    for(int x=1;x<=N && 2*p4[x]<Le;x++){ long j=fptr[x]; u64 b=2*p4[x]; u64 lim=Le-b; while(j<m && S[j]<lim){ push((u32)(b+S[j]-L),0,Wt[j]); j++; } fptr[x]=j; }
    while(pA2<nA2 && A2L[pA2]<Le){ push((u32)(A2L[pA2]-L),1,1); pA2++; }
    while(pA1<nA1 && A1L[pA1]<Le){ push((u32)(A1L[pA1]-L),2,1); pA1++; }
    while(pA0<=N && 4*p4[pA0]<Le){ push((u32)(4*p4[pA0]-L),3,1); pA0++; }
    radix();
    int kL=bucketOf(L), kH=bucketOf(Le-1);
    u64 seen=0;
    for(long a=0;a<ne;){
      long b=a; u32 o=E[a].off; long F=0,A2=0,A1=0,A0=0;
      while(b<ne && E[b].off==o){ u32 t=E[b].tw>>8, w=E[b].tw&255; if(t==0)F+=w; else if(t==1)A2++; else if(t==2)A1++; else A0++; b++; }
      long v=V[o]; seen+=v; V[o]=0;
      long t=v+F-A2+A1+A0;
      if(t%3){fprintf(stderr,"not divisible by 3 at %llu\n",(unsigned long long)(L+o));return 3;}
      long u=t/3, uxxyz=F-2*A2-A1-A0, ud=u-uxxyz-A2-A1-A0;
      if(uxxyz<0||ud<0||u<1){fprintf(stderr,"negative type count at %llu\n",(unsigned long long)(L+o));return 3;}
      long r=24*ud+12*uxxyz+6*A2+4*A1+A0;
      u64 n=L+o; rec(n, kL==kH? kL : bucketOf(n), (unsigned)u, (unsigned)r);
      a=b;
    }
    // remaining n: only all-distinct representations, u = V/3, r = 24u
    u64 *Vw=(u64*)V; u64 nw=(Le-L+7)/8;
    for(u64 q=0;q<nw;q++){ u64 x=Vw[q]; if(!x) continue; Vw[q]=0;
      for(int bt=0;bt<8;bt++){ unsigned v=(x>>(8*bt))&255; if(!v) continue; seen+=v;
        if(v%3){fprintf(stderr,"not divisible by 3 at %llu\n",(unsigned long long)(L+8*q+bt));return 3;}
        u64 n=L+8*q+bt; rec(n, kL==kH? kL : bucketOf(n), v/3, 8*v); } }
    if(seen!=added){fprintf(stderr,"byte overflow in window %llu\n",(unsigned long long)L);return 4;}
  }
  fprintf(big,"RANGE %llu %llu increments %llu\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)incTotal);
  for(int k=0;k<16;k++){ if(!cnt[k]) continue;
    fprintf(big,"B %d %llu %llu %llu\n",k,(unsigned long long)sumU[k],(unsigned long long)sumR[k],(unsigned long long)cnt[k]);
    for(int u=0;u<MAXU;u++) if(histU[k][u]) fprintf(big,"HU %d %d %llu\n",k,u,(unsigned long long)histU[k][u]);
    for(int r=0;r<MAXR;r++) if(histR[k][r]) fprintf(big,"HR %d %d %llu\n",k,r,(unsigned long long)histR[k][r]); }
  for(int u=0;u<MAXU;u++) if(firstU[u]) fprintf(big,"FU %d %llu\n",u,(unsigned long long)firstU[u]);
  for(int r=0;r<MAXR;r++) if(firstR[r]) fprintf(big,"FR %d %llu\n",r,(unsigned long long)firstR[r]);
  fclose(big); if(dump) fclose(dump);
  return 0;
}

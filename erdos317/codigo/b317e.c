// b317e.c -- b317c.c extended to 143 <= n <= 186, where 143 = 11*13 is the only k<=n
// with two prime factors >= 11 that are distinct (11*17 = 187).  Branch on d_143 in {0,1,-1}:
// 143 is removed from G_11 (j=13) and from G_13 (j=11); l_p is the lcm of the remaining j,
// and N' = N - d_143*L/143 must be reachable by the partitioned system (S, G_p).
// Modulo p^{e_p}, L/143 vanishes except for p = 11, 13.  Everything else as in b317c.c.
// Original header of b317c.c follows.
// b317c.c -- generalization of b317a.c for 49 <= n <= 142.
// Smooth part S = 7-smooth k<=n, D = lcm(S).  Group primes: every prime p>=11, with
// G_p = {jp : 1<=j<=m_p=floor(n/p)}.  For n<=142 any product of two primes >=11 that is <=n
// is 11*11=121 (inside G_11, j=11), so the groups and S partition {1..n}.
// e_p = v_p(L) (2 for p=11 when n>=121, else 1), l_p = lcm(1..m_p), K_p = L/(p*l_p),
// c_p = sum_j d_{jp} l_p/j.  Then N = (L/D)*a + sum_p c_p*K_p, and modulo p^{e_p} every term
// except c_p*K_p vanishes while K_p is a unit, so N == c_p*K_p (mod p^{e_p}).
// Same enumeration as b317a (sorted CRT classes of primes p>n/2, then filters, then exact
// DFS + smooth bitset).  The smooth bitset is a single array; the witness for the smooth
// part is rebuilt by recursive meet in the middle.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef unsigned __int128 u128;
static int cmp128(const void*a,const void*b){ u128 x=*(const u128*)a,y=*(const u128*)b; return x<y?-1:(x>y?1:0); }
static int isprime(int x){ if(x<2) return 0; for(int d=2;d*d<=x;d++) if(x%d==0) return 0; return 1; }
static long long modinv(long long a,long long m){ long long r0=m,r1=((a%m)+m)%m,s0=0,s1=1; while(r1){ long long q=r0/r1,t; t=r0-q*r1;r0=r1;r1=t; t=s0-q*s1;s0=s1;s1=t; } if(r0!=1){fprintf(stderr,"no inverse\n");exit(1);} return ((s0%m)+m)%m; }
static int vp(long long x,int p){ int e=0; while(x%p==0){x/=p;e++;} return e; }

#define MAXB 64
static int n, nb, bp[MAXB], bm[MAXB], be[MAXB]; static long long bmod[MAXB], bl[MAXB], wp[MAXB];
static int ncv[MAXB], *cv[MAXB]; static uint32_t *cpos[MAXB], *cneg[MAXB];
static int *resstart[MAXB], *reslist[MAXB]; static unsigned char *allowed[MAXB]; static uint64_t coef64[MAXB];
static int ns, sk[512]; static uint64_t D; static int jex[MAXB]; static long long Tmod[MAXB];

// bitset utilities over [-R,R]
static uint64_t *bs_new(int64_t R){ size_t nw=((size_t)(2*R+1)+63)/64; uint64_t *b=calloc(nw,8); if(!b){fprintf(stderr,"oom\n");exit(1);} return b; }
static inline int bs_get(const uint64_t*b,int64_t R,int64_t v){ if(v<-R||v>R) return 0; uint64_t i=(uint64_t)(v+R); return (b[i>>6]>>(i&63))&1; }
// reachable signed sums of steps[0..m-1] as bitset over [-R,R], R=sum steps
static uint64_t *reach(const int64_t*steps,int m,int64_t *Rout){
  int64_t R=0; for(int i=0;i<m;i++) R+=steps[i]; *Rout=R;
  size_t nw=((size_t)(2*R+1)+63)/64; uint64_t *a=bs_new(R),*b=bs_new(R);
  { uint64_t i0=(uint64_t)R; a[i0>>6]|=1ULL<<(i0&63); }
  for(int i=0;i<m;i++){ uint64_t s=steps[i], ws=s>>6; int sh=s&63; memcpy(b,a,nw*8);
    for(size_t w=0;w<nw;w++){ uint64_t v=a[w]; if(!v) continue;
      size_t t=w+ws; if(t<nw){ b[t]|=v<<sh; if(sh&&t+1<nw) b[t+1]|=v>>(64-sh); }
      if(w>=ws){ size_t u=w-ws; b[u]|=v>>sh; if(sh&&u>=1) b[u-1]|=v<<(64-sh); } }
    uint64_t *t=a;a=b;b=t; }
  free(b); return a; }
// find d in {-1,0,1}^m with sum d_i steps_i = target (target known reachable). returns 1 on success
static int rebuild(const int64_t*steps,int m,int64_t target,signed char*d){
  if(m<=12){ long long tot=1; for(int i=0;i<m;i++) tot*=3;
    for(long long t=0;t<tot;t++){ long long x=t; int64_t s=0; for(int i=0;i<m;i++){ int e=(int)(x%3)-1; x/=3; s+=e*steps[i]; }
      if(s==target){ x=t; for(int i=0;i<m;i++){ d[i]=(signed char)((x%3)-1); x/=3; } return 1; } }
    return 0; }
  int h=m/2; int64_t R1,R2; uint64_t *b1=reach(steps,h,&R1), *b2=reach(steps+h,m-h,&R2);
  int64_t lo=target-R1; if(lo<-R2) lo=-R2; int64_t hi=target+R1; if(hi>R2) hi=R2;
  int64_t found=INT64_MIN;
  for(int64_t x=lo;x<=hi;x++){ if(bs_get(b2,R2,x) && bs_get(b1,R1,target-x)){ found=x; break; } }
  free(b1); free(b2); if(found==INT64_MIN) return 0;
  if(!rebuild(steps,h,target-found,d)) return 0;
  return rebuild(steps+h,m-h,found,d+h); }

int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: b317c n\n");return 1;}
  n=atoi(argv[1]); if(n<143||n>186){fprintf(stderr,"143<=n<=186 only\n");return 1;}
  int small[4]={2,3,5,7};
  // L as exponent vector
  int ev[200]; memset(ev,0,sizeof ev); for(int p=2;p<=n;p++) if(isprime(p)){ int e=0; long long q=1; while(q*p<=n){q*=p;e++;} ev[p]=e; }
  D=1; for(int i=0;i<4;i++){ for(int e=0;e<ev[small[i]];e++) D*=small[i]; }
  ns=0; for(int k=1;k<=n;k++){ int x=k; for(int i=0;i<4;i++) while(x%small[i]==0) x/=small[i]; if(x==1) sk[ns++]=k; }
  nb=0; for(int p=11;p<=n;p++) if(isprime(p)){ bp[nb]=p; bm[nb]=n/p; be[nb]=ev[p]; long long q=1; for(int e=0;e<ev[p];e++) q*=p; bmod[nb]=q; jex[nb]=(p==11?13:(p==13?11:0)); nb++; }
  // partition check
  { static int cover[200]; memset(cover,0,sizeof cover); for(int i=0;i<ns;i++) cover[sk[i]]++;
    for(int i=0;i<nb;i++) for(int j=1;j<=bm[i];j++) if(j!=jex[i]) cover[j*bp[i]]++; cover[143]++;
    for(int k=1;k<=n;k++) if(cover[k]!=1){fprintf(stderr,"not a partition at %d\n",k);return 1;} }
  // P' = prod p^e (mod 2^64) and inverse
  uint64_t P64=1; for(int i=0;i<nb;i++) for(int e=0;e<be[i];e++) P64*=(uint64_t)bp[i];
  uint64_t Pinv=1; { uint64_t x=P64; for(int it=0;it<7;it++) Pinv*=2-x*Pinv; }
  if(P64*Pinv!=1){fprintf(stderr,"inv\n");return 1;}
  double bound=0;
  for(int i=0;i<nb;i++){
    int p=bp[i], m=bm[i]; long long l=1; for(int j=1;j<=m;j++){ if(j==jex[i]) continue; long long a=l,b=j; while(b){long long t=a%b;a=b;b=t;} l=l/a*j; } bl[i]=l;
    // exponent vector of K_p = L/(p*l)
    long long Kmod=1%bmod[i]; uint64_t K64=1;
    for(int q=2;q<=n;q++) if(ev[q]){ int e=ev[q]-(q==p)-vp(l,q); if(e<0){fprintf(stderr,"neg exp\n");return 1;}
      if(q==p && e!=0){fprintf(stderr,"K_p not a unit mod p\n");return 1;}
      for(int t=0;t<e;t++){ Kmod=(Kmod*(q%bmod[i]))%bmod[i]; K64*=(uint64_t)q; } }
    wp[i]=Kmod; coef64[i]=K64;
    double H=0; for(int j=1;j<=m;j++) if(j!=jex[i]) H+=1.0/j; int R=(int)(l*H+1.5);
    { long long tm=1%bmod[i]; for(int q=2;q<=n;q++) if(ev[q]){ int e=ev[q]-(q==11)-(q==13); for(int t=0;t<e;t++) tm=(tm*(q%bmod[i]))%bmod[i]; } Tmod[i]=tm;
      if(p!=11 && p!=13 && tm!=0){fprintf(stderr,"L/143 not 0 mod p^e\n");return 1;} }
    char *seen=calloc(2*R+1,1); uint32_t *sp=calloc(2*R+1,4),*sn=calloc(2*R+1,4);
    long long tot=1; for(int j=1;j<=m;j++) if(j!=jex[i]) tot*=3;
    for(long long t=0;t<tot;t++){ long long x=t,c=0; uint32_t pm=0,nm=0;
      for(int j=1;j<=m;j++){ if(j==jex[i]) continue; int d=(int)(x%3)-1; x/=3; c+=d*(l/j); if(d==1) pm|=1u<<j; if(d==-1) nm|=1u<<j; }
      if(!seen[c+R]){ seen[c+R]=1; sp[c+R]=pm; sn[c+R]=nm; } }
    int cnt=0; for(int v=0;v<=2*R;v++) cnt+=seen[v];
    ncv[i]=cnt; cv[i]=malloc(sizeof(int)*cnt); cpos[i]=malloc(4*cnt); cneg[i]=malloc(4*cnt);
    cnt=0; for(int v=0;v<=2*R;v++) if(seen[v]){ cv[i][cnt]=v-R; cpos[i][cnt]=sp[v]; cneg[i][cnt]=sn[v]; cnt++; }
    free(seen);free(sp);free(sn);
    long long M=bmod[i]; resstart[i]=calloc(M+1,sizeof(int)); reslist[i]=malloc(sizeof(int)*ncv[i]); allowed[i]=calloc(M,1);
    int *cr=calloc(M,sizeof(int));
    for(int t=0;t<ncv[i];t++){ long long r=((((long long)cv[i][t])%M+M)%M*wp[i])%M; cr[r]++; allowed[i][r]=1; }
    for(long long r=0;r<M;r++) resstart[i][r+1]=resstart[i][r]+cr[r];
    memset(cr,0,sizeof(int)*M);
    for(int t=0;t<ncv[i];t++){ long long r=((((long long)cv[i][t])%M+M)%M*wp[i])%M; reslist[i][resstart[i][r]+cr[r]++]=t; }
    free(cr);
    double mx=0; for(int t=0;t<ncv[i];t++) if(fabs((double)cv[i][t])>mx) mx=fabs((double)cv[i][t]);
    bound+=mx*(double)D/((double)p*(double)l);
  }
  uint64_t T64=1; for(int q=2;q<=n;q++) if(ev[q]){ int e=ev[q]-(q==11)-(q==13); for(int t=0;t<e;t++) T64*=(uint64_t)q; }
  bound+=(double)D/143.0+1.0;
  // smooth bitset
  int64_t steps[512]; for(int i=0;i<ns;i++){ if(D%sk[i]){fprintf(stderr,"D\n");return 1;} steps[i]=(int64_t)(D/sk[i]); }
  int64_t Amax; uint64_t *A=reach(steps,ns,&Amax);
  if(bound+1e6 > 1e18){fprintf(stderr,"bound\n");return 1;}
  int top[MAXB],nt=0,rest[MAXB],nr=0; double frac[MAXB];
  for(int i=0;i<nb;i++){ long long c=0; for(long long r=0;r<bmod[i];r++) c+=allowed[i][r]; frac[i]=(double)c/bmod[i]; if(bm[i]==1) top[nt++]=i; else rest[nr++]=i; }
  for(int a=0;a<nr;a++) for(int b=a+1;b<nr;b++) if(frac[rest[b]]<frac[rest[a]]){int t=rest[a];rest[a]=rest[b];rest[b]=t;}
  u128 Q=1; size_t ncls=1; for(int t=0;t<nt;t++){ Q*=(u128)bp[top[t]]; ncls*=3; }
  if(ncls>43046721){fprintf(stderr,"n=%d: 3^%d classes exceed the 0.7 GB memory cap\n",n,nt);return 2;}
  u128 *cls=malloc(sizeof(u128)*ncls); if(!cls){fprintf(stderr,"oom\n");return 1;}
  cls[0]=0; size_t cur=1; u128 Mc=1;
  for(int t=0;t<nt;t++){ int i=top[t]; long long p=bp[i]; long long r3[3]={0,wp[i]%p,(p-wp[i]%p)%p}; long long Mi=modinv((long long)(Mc%p),p);
    for(size_t z=0;z<cur;z++){ u128 x=cls[z]; long long xr=(long long)(x%p);
      for(int e=2;e>=0;e--){ long long tt=(((r3[e]-xr)%p+p)%p*Mi)%p; u128 y=x+(u128)tt*Mc; if(e==0) cls[z]=y; else cls[cur*e+z]=y; } }
    cur*=3; Mc*=(u128)p; }
  qsort(cls,ncls,sizeof(u128),cmp128);
  // Lemma 1 for the small primes 2,3,5,7: N mod q must lie in R_q (q = p^{e_p}), where R_q is the
  // set of sums of d_k L/k mod q over the multiples k of p (all other terms vanish mod q).
  unsigned char *allowS[4]; long long qS[4];
  for(int s=0;s<4;s++){ int p=small[s]; long long q=1; for(int e=0;e<ev[p];e++) q*=p; qS[s]=q;
    unsigned char *R=calloc(q,1),*R2=calloc(q,1); R[0]=1;
    for(int k=p;k<=n;k+=p){ long long t=1%q; for(int r=2;r<=n;r++) if(ev[r]){ int e=ev[r]-vp(k,r); for(int u=0;u<e;u++) t=(t*(r%q))%q; }
      memcpy(R2,R,q); for(long long x=0;x<q;x++) if(R[x]){ R2[(x+t)%q]=1; R2[((x-t)%q+q)%q]=1; } memcpy(R,R2,q); }
    free(R2); allowS[s]=R; }
  long long cand=0,passed=0,leaves=0; int choice[MAXB];
  for(unsigned long long per=0;;per++) for(size_t z=0;z<ncls;z++){
    u128 N=(u128)per*Q+cls[z]; if(N==0) continue; cand++;
    { int okS=1; for(int t=0;t<4;t++) if(!allowS[t][(long long)(N%(u128)qS[t])]){okS=0;break;} if(!okS) continue; }
    long long rN[MAXB]; for(int a=0;a<nr;a++) rN[a]=(long long)(N%(u128)bmod[rest[a]]);
    int found=0, dsel=0; int anyp=0;
    for(int db=0;db<3 && !found;db++){ int d=(db==0?0:(db==1?1:-1));
    long long rr[MAXB]; int ok=1;
    for(int a=0;a<nr;a++){ int i=rest[a]; long long M=bmod[i]; rr[a]=((rN[a]-d*Tmod[i])%M+M)%M; if(!allowed[i][rr[a]]){ok=0;break;} }
    if(!ok) continue; passed++; anyp=1;
    uint64_t base=(uint64_t)N-(uint64_t)(int64_t)d*T64;
    for(int t=0;t<nt;t++){ int i=top[t]; long long r=(long long)(N%(u128)bmod[i]); int s=resstart[i][r]; if(resstart[i][r+1]-s!=1){fprintf(stderr,"top\n");return 1;} choice[i]=reslist[i][s]; base-=(uint64_t)(int64_t)cv[i][choice[i]]*coef64[i]; }
    int depth=0, pos[MAXB]; uint64_t acc[MAXB+1]; acc[0]=base;
    if(nr==0){ leaves++; int64_t av=(int64_t)(base*Pinv); found=bs_get(A,Amax,av); }
    else pos[0]=resstart[rest[0]][rr[0]]-1;
    while(nr>0 && depth>=0){ int i=rest[depth]; pos[depth]++;
      if(pos[depth]>=resstart[i][rr[depth]+1]){ depth--; continue; }
      int idx=reslist[i][pos[depth]]; choice[i]=idx; acc[depth+1]=acc[depth]-(uint64_t)(int64_t)cv[i][idx]*coef64[i];
      if(depth==nr-1){ leaves++; int64_t av=(int64_t)(acc[depth+1]*Pinv); if(bs_get(A,Amax,av)){found=1;break;} }
      else { depth++; pos[depth]=resstart[rest[depth]][rr[depth]]-1; } }
    if(found) dsel=d; }
    (void)anyp;
    if(!found) continue;
    uint64_t fin=(uint64_t)N-(uint64_t)(int64_t)dsel*T64; for(int i=0;i<nb;i++) fin-=(uint64_t)(int64_t)cv[i][choice[i]]*coef64[i];
    int64_t av=(int64_t)(fin*Pinv);
    free(A); free(cls);
    signed char dl[256]; memset(dl,0,sizeof dl);
    for(int i=0;i<nb;i++) for(int j=1;j<=bm[i];j++){ if(j==jex[i]) continue; if(cpos[i][choice[i]]>>j&1) dl[j*bp[i]]=1; if(cneg[i][choice[i]]>>j&1) dl[j*bp[i]]=-1; }
    dl[143]=(signed char)dsel;
    signed char ds[512]; if(!rebuild(steps,ns,av,ds)){fprintf(stderr,"rebuild failed\n");return 1;}
    for(int i=0;i<ns;i++) dl[sk[i]]=ds[i];
    char buf[64],tmp[64]; int bl2=0,tl=0; u128 x=N; while(x){tmp[tl++]='0'+(int)(x%10);x/=10;} while(tl) buf[bl2++]=tmp[--tl]; buf[bl2]=0;
    printf("n=%d B=%s d143=%d cand=%lld passed=%lld dfs=%lld ns=%d D=%llu Amax=%lld nb=%d ntop=%d bound=%.3g pos=",n,buf,dsel,cand,passed,leaves,ns,(unsigned long long)D,(long long)Amax,nb,nt,bound);
    int f=1; for(int k=1;k<=n;k++) if(dl[k]==1){printf(f?"%d":",%d",k);f=0;}
    printf(" neg="); f=1; for(int k=1;k<=n;k++) if(dl[k]==-1){printf(f?"%d":",%d",k);f=0;}
    printf("\n"); return 0;
  }
}

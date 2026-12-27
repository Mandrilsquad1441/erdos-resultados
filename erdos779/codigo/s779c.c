#include <time.h>
/* Search for Deaconescu witnesses (Erdos #779).  Only a filter: every output record is
   proved afterwards by ver779a.py and ver779b.py; nothing depends on this program.
   Q = p_1...p_j, p = Q*k+1, N = p_1...p_n + p.  Montgomery arithmetic, Miller-Rabin.
   ./s779c plist j klo khi logB
       k in [klo,khi] with Q*k+1 free of prime factors <= 2^logB and a strong probable prime
       to the bases p_{j+1}..p_{j+8}, some base giving a^((p-1)/2) = -1 (needed for q = 2).
   ./s779c nsearch nlo nhi step j logB plistfile
       for n = nlo, nlo+step, ..., nhi: sieve N by the primes in (p_n, 2^logB], then take the
       first listed k (increasing) with N a strong probable prime to p_{j+1}, p_{j+2};
       prints "n j k" (or "n j NONE" if the list is exhausted).
   ./s779c joint n j klo khi logB
       one n: sieve p and N together over k in [klo,khi], same tests, first hit.
   cc -O3 -march=native -o s779c s779c.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef __uint128_t u128;
#define MAXL 400
typedef struct { int L; u64 d[MAXL]; } big;

static void big_set(big*a,u64 v){memset(a,0,sizeof(*a));a->d[0]=v;a->L=1;}
static void big_mulsmall(big*a,u64 m){u128 c=0;for(int i=0;i<a->L;i++){c+=(u128)a->d[i]*m;a->d[i]=(u64)c;c>>=64;} if(c){a->d[a->L++]=(u64)c;}}
static void big_addsmall(big*a,u64 v){u128 c=v;for(int i=0;i<a->L&&c;i++){c+=a->d[i];a->d[i]=(u64)c;c>>=64;} if(c){a->d[a->L++]=(u64)c;}}
static void big_add(big*r,const big*a,const big*b){int L=a->L>b->L?a->L:b->L;u128 c=0;for(int i=0;i<L;i++){u128 s=c;if(i<a->L)s+=a->d[i];if(i<b->L)s+=b->d[i];r->d[i]=(u64)s;c=s>>64;}r->L=L;if(c)r->d[r->L++]=(u64)c;}
static int big_bits(const big*a){int L=a->L;while(L>1&&a->d[L-1]==0)L--;u64 t=a->d[L-1];int b=0;while(t){b++;t>>=1;}return 64*(L-1)+b;}
static u64 big_modsmall(const big*a,u64 m){u128 r=0;for(int i=a->L-1;i>=0;i--){r=((r<<64)|a->d[i])%m;}return (u64)r;}

/* Montgomery arithmetic modulo odd x with L limbs */
static int ML; static u64 Mx[MAXL], Minv, MR1[MAXL], MR2[MAXL];
static void mont_mul(u64*r,const u64*a,const u64*b){
  u64 t[2*MAXL+2]; memset(t,0,sizeof(u64)*(ML+2));
  for(int i=0;i<ML;i++){
    u128 c=0; u64 ai=a[i];
    for(int k=0;k<ML;k++){c+=(u128)ai*b[k]+t[k];t[k]=(u64)c;c>>=64;}
    c+=t[ML]; t[ML]=(u64)c; t[ML+1]=(u64)(c>>64);
    u64 m=t[0]*Minv; c=(u128)m*Mx[0]+t[0]; c>>=64;
    for(int k=1;k<ML;k++){c+=(u128)m*Mx[k]+t[k];t[k-1]=(u64)c;c>>=64;}
    c+=t[ML]; t[ML-1]=(u64)c; c>>=64; t[ML]=t[ML+1]+(u64)c;
  }
  /* conditional subtract */
  int ge=1; if(t[ML]==0){for(int k=ML-1;k>=0;k--){if(t[k]!=Mx[k]){ge=t[k]>Mx[k];break;}}}
  if(ge){u64 br=0;for(int k=0;k<ML;k++){u128 s=(u128)t[k]-Mx[k]-br;r[k]=(u64)s;br=(s>>64)?1:0;}}
  else memcpy(r,t,sizeof(u64)*ML);
}

static void mont_sqr(u64*r,const u64*a){
  u64 t[2*MAXL+2]; memset(t,0,sizeof(u64)*(2*ML+1));
  for(int i=0;i<ML;i++){ u128 c=0; u64 ai=a[i];
    for(int k=i+1;k<ML;k++){ c+=(u128)ai*a[k]+t[i+k]; t[i+k]=(u64)c; c>>=64; }
    t[i+ML]=(u64)c; }
  { u64 cr=0; for(int k=0;k<2*ML;k++){ u64 nc=t[k]>>63; t[k]=(t[k]<<1)|cr; cr=nc; } }
  { u128 c=0; for(int i=0;i<ML;i++){ c+=(u128)a[i]*a[i]+t[2*i]; t[2*i]=(u64)c; c>>=64; c+=t[2*i+1]; t[2*i+1]=(u64)c; c>>=64; } }
  u64 extra=0;
  for(int i=0;i<ML;i++){ u64 m=t[i]*Minv; u128 c=0;
    for(int k=0;k<ML;k++){ c+=(u128)m*Mx[k]+t[i+k]; t[i+k]=(u64)c; c>>=64; }
    u128 s=(u128)t[i+ML]+(u64)c+extra; t[i+ML]=(u64)s; extra=(u64)(s>>64); }
  u64*h=t+ML; int ge=1;
  if(!extra){ for(int k=ML-1;k>=0;k--){ if(h[k]!=Mx[k]){ ge=h[k]>Mx[k]; break; } } }
  if(ge){ u64 br=0; for(int k=0;k<ML;k++){ u128 d=(u128)h[k]-Mx[k]-br; r[k]=(u64)d; br=(d>>64)?1:0; } }
  else memcpy(r,h,sizeof(u64)*ML);
}
static void mont_setup(const big*x){
  ML=x->L; while(ML>1&&x->d[ML-1]==0)ML--; memcpy(Mx,x->d,sizeof(u64)*ML);
  u64 inv=1; for(int i=0;i<7;i++) inv*=2-Mx[0]*inv; Minv=(u64)(-inv);
  /* R mod x and R^2 mod x by doubling from 1 */
  u64 v[MAXL+1]; memset(v,0,sizeof(v)); v[0]=1;
  for(int s=0;s<2*64*ML;s++){
    u64 c=0; for(int k=0;k<ML;k++){u64 nc=v[k]>>63; v[k]=(v[k]<<1)|c; c=nc;} v[ML]=c;
    int ge=1; if(v[ML]==0){for(int k=ML-1;k>=0;k--){if(v[k]!=Mx[k]){ge=v[k]>Mx[k];break;}}}
    if(ge){u64 br=0;for(int k=0;k<ML;k++){u128 d=(u128)v[k]-Mx[k]-br;v[k]=(u64)d;br=(d>>64)?1:0;} v[ML]=0;}
    if(s==64*ML-1) memcpy(MR1,v,sizeof(u64)*ML);
  }
  memcpy(MR2,v,sizeof(u64)*ML);
}
/* Strong probable-prime (Miller-Rabin) test to one base; x odd > base */
static void powmod_mont(u64*acc,const u64*bm,const big*e){
  static u64 tab[16][MAXL]; u64 tmp[MAXL];
  memcpy(tab[1],bm,sizeof(u64)*ML); mont_mul(tmp,bm,bm);
  for(int w=3;w<16;w+=2) mont_mul(tab[w],tab[w-2],tmp);
  int nb=big_bits(e);
  memcpy(acc,MR1,sizeof(u64)*ML);
  int i=nb-1;
  while(i>=0){
    int bit=(e->d[i/64]>>(i%64))&1;
    if(!bit){mont_sqr(acc,acc);i--;continue;}
    int l=i-3; if(l<0)l=0;
    while(!((e->d[l/64]>>(l%64))&1)) l++;
    int val=0; for(int t=i;t>=l;t--){val=(val<<1)|((e->d[t/64]>>(t%64))&1); mont_sqr(acc,acc);}
    mont_mul(acc,acc,tab[val]); i=l-1;
  }
}
static int mr_test(const big*x,u64 base){
  mont_setup(x);
  u64 b[MAXL],acc[MAXL],m1[MAXL]; memset(b,0,sizeof(b)); b[0]=base;
  mont_mul(b,b,MR2);
  /* m1 = Montgomery form of -1 = x - R mod x */
  { u64 br=0; for(int k=0;k<ML;k++){u128 s=(u128)Mx[k]-MR1[k]-br; m1[k]=(u64)s; br=(s>>64)?1:0;} }
  big d=*x; d.d[0]-=1; int s=0;
  while(!(d.d[0]&1)){ /* shift right by 1 */
    for(int k=0;k<d.L;k++){ d.d[k]=(d.d[k]>>1)|((k+1<d.L)?(d.d[k+1]<<63):0); } s++; }
  powmod_mont(acc,b,&d);
  if(!memcmp(acc,MR1,sizeof(u64)*ML)) return 1;
  if(!memcmp(acc,m1,sizeof(u64)*ML)) return (s==1)?2:1;
  for(int r=1;r<s;r++){ mont_sqr(acc,acc); if(!memcmp(acc,m1,sizeof(u64)*ML)) return (r==s-1)?2:1; if(!memcmp(acc,MR1,sizeof(u64)*ML)) return 0; }
  return 0;
}
static int fermat(const big*x,u64 base){ return mr_test(x,base); }
static u64 inv_mod(u64 a,u64 m){ long long t=0,nt=1; long long r=m,nr=a%m; while(nr){long long q=r/nr; long long tt=t-q*nt;t=nt;nt=tt; long long rr=r-q*nr;r=nr;nr=rr;} if(t<0)t+=m; return (u64)t;}


static uint32_t *pr; static u64 np;
static void gen_primes(int logB){
  u64 B=1ULL<<logB; uint8_t*cmp=calloc(B/2+1,1);
  for(u64 i=3;i*i<=B;i+=2) if(!cmp[i/2]) for(u64 j=i*i;j<=B;j+=2*i) cmp[j/2]=1;
  np=1; for(u64 i=3;i<=B;i+=2) if(!cmp[i/2]) np++;
  pr=malloc(sizeof(uint32_t)*np); np=0; pr[np++]=2; for(u64 i=3;i<=B;i+=2) if(!cmp[i/2]) pr[np++]=(uint32_t)i;
  free(cmp);
}
static int p_test(const big*p,int j){ /* strong PRP to bases pr[j..j+7], and some base gives a^((p-1)/2) = -1 */
  int euler=0;
  for(int t=0;t<8;t++){ int r=mr_test(p,pr[j+t]); if(!r) return 0; if(r==2){euler=1; if(t>=3) break;} }
  return euler;
}
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: plist j klo khi logB | nsearch nlo nhi step j logB plistfile\n");return 1;}
  if(!strcmp(argv[1],"plist")){
    int j=atoi(argv[2]); long klo=atol(argv[3]), khi=atol(argv[4]); int logB=atoi(argv[5]);
    gen_primes(logB);
    big Q; big_set(&Q,1); for(int t=0;t<j;t++) big_mulsmall(&Q,pr[t]);
    long K=khi-klo+1; uint8_t*ok=malloc(K); memset(ok,1,K);
    for(u64 a=j;a<np;a++){ u64 l=pr[a]; u64 qi=inv_mod(big_modsmall(&Q,l),l); u64 r=(l-qi)%l; /* k == r mod l => l | Qk+1 */
      u64 st = (u64)klo%l<=r ? (u64)klo + (r-(u64)klo%l) : (u64)klo + (l-((u64)klo%l)) + r;
      for(u64 k=st;k<=(u64)khi;k+=l) ok[k-klo]=0; }
    long cnt=0; for(long i=0;i<K;i++) cnt+=ok[i];
    fprintf(stderr,"plist j=%d bitsQ=%d k in [%ld,%ld] survivors=%ld\n",j,big_bits(&Q),klo,khi,cnt);
    double t0=now(); long tested=0,found=0;
    for(long k=klo;k<=khi;k++){ if(!ok[k-klo]) continue; big p=Q; big_mulsmall(&p,(u64)k); big_addsmall(&p,1); tested++;
      if(p_test(&p,j)){ printf("%ld\n",k); fflush(stdout); found++; }
      if(tested%20000==0) fprintf(stderr,"  k=%ld tested=%ld found=%ld t=%.0f\n",k,tested,found,now()-t0); }
    fprintf(stderr,"done tested=%ld found=%ld t=%.0f\n",tested,found,now()-t0); return 0;
  }
  if(!strcmp(argv[1],"nsearch")){
    int nlo=atoi(argv[2]),nhi=atoi(argv[3]),step=atoi(argv[4]),j=atoi(argv[5]),logB=atoi(argv[6]);
    gen_primes(logB);
    FILE*f=fopen(argv[7],"r"); long cap=1<<20, nk=0; long*ks=malloc(sizeof(long)*cap); long kk;
    while(fscanf(f,"%ld",&kk)==1){ if(nk==cap){cap*=2;ks=realloc(ks,sizeof(long)*cap);} ks[nk++]=kk; } fclose(f);
    for(long i=1;i<nk;i++) if(ks[i]<=ks[i-1]){fprintf(stderr,"plist not increasing\n");return 1;}
    big Q; big_set(&Q,1); for(int t=0;t<j;t++) big_mulsmall(&Q,pr[t]);
    big P; big_set(&P,1); for(int t=0;t<nlo;t++) big_mulsmall(&P,pr[t]);
    uint32_t*qinv=malloc(4*np),*Pm=malloc(4*np);
    for(u64 a=0;a<np;a++){ u64 l=pr[a]; if(a<(u64)j){qinv[a]=0;Pm[a]=0;continue;} qinv[a]=(uint32_t)inv_mod(big_modsmall(&Q,l),l); Pm[a]=(uint32_t)big_modsmall(&P,l); }
    uint8_t*okN=malloc(nk); uint8_t*dense=malloc((size_t)ks[nk-1]+1);
    fprintf(stderr,"nsearch j=%d bitsQ=%d plist=%ld (kmax %ld)\n",j,big_bits(&Q),nk,ks[nk-1]);
    for(int n=nlo;n<=nhi;n+=step){
      if(n>nlo){ for(int t=n-step;t<n;t++){ big_mulsmall(&P,pr[t]); for(u64 a=j;a<np;a++){ Pm[a]=(uint32_t)(((u64)Pm[a]*pr[t])%pr[a]); } } }
      double t0=now();
      /* okN[i]=0 if some prime l in (p_n, B] divides P + Q k_i + 1 */
      { u64 KM=(u64)ks[nk-1]; memset(dense,0,KM+1);
        for(u64 a=n;a<np;a++){ u64 l=pr[a]; u64 r=(u64)(((u128)((Pm[a]+1)%l)*qinv[a])%l); r=(l-r)%l; /* k == r mod l => l | P+Qk+1 */
          if(r==0) r=l; for(u64 k=r;k<=KM;k+=l) dense[k]=1; }
        for(long i=0;i<nk;i++) okN[i]=!dense[ks[i]]; }
      long surv=0; for(long i=0;i<nk;i++) surv+=okN[i];
      double t1=now(); long nt=0; int hit=0;
      for(long i=0;i<nk;i++){ if(!okN[i]) continue; big p=Q; big_mulsmall(&p,(u64)ks[i]); big_addsmall(&p,1); big N; big_add(&N,&P,&p); nt++;
        if(!mr_test(&N,pr[j])) continue; if(!mr_test(&N,pr[j+1])) continue;
        printf("%d %d %ld\n",n,j,ks[i]); fflush(stdout); hit=1;
        fprintf(stderr,"n=%d hit k=%ld idx=%ld Ntests=%ld surv=%ld sieve=%.0fs test=%.0fs\n",n,ks[i],i,nt,surv,t1-t0,now()-t1); break; }
      if(!hit){ printf("%d %d NONE\n",n,j); fflush(stdout); fprintf(stderr,"n=%d NONE Ntests=%ld surv=%ld\n",n,nt,surv);} }
    return 0;
  }
  if(!strcmp(argv[1],"joint")){ /* joint sieve of p and N for one n over k in [klo,khi]; first hit */
    int n=atoi(argv[2]),j=atoi(argv[3]); long klo=atol(argv[4]),khi=atol(argv[5]); int logB=atoi(argv[6]);
    gen_primes(logB);
    big Q; big_set(&Q,1); for(int t=0;t<j;t++) big_mulsmall(&Q,pr[t]);
    big P; big_set(&P,1); for(int t=0;t<n;t++) big_mulsmall(&P,pr[t]);
    long K=khi-klo+1; uint8_t*ok=malloc(K); memset(ok,1,K);
    for(u64 a=j;a<np;a++){ u64 l=pr[a]; u64 qi=inv_mod(big_modsmall(&Q,l),l);
      u64 r1=(l-qi)%l; /* l | Qk+1 */
      u64 st=(u64)klo%l<=r1 ? (u64)klo+(r1-(u64)klo%l) : (u64)klo+(l-((u64)klo%l))+r1;
      for(u64 k=st;k<=(u64)khi;k+=l) ok[k-klo]=0;
      if(a>=(u64)n){ u64 pm=big_modsmall(&P,l); u64 r2=(u64)(((u128)((pm+1)%l)*qi)%l); r2=(l-r2)%l; /* l | P+Qk+1 */
        st=(u64)klo%l<=r2 ? (u64)klo+(r2-(u64)klo%l) : (u64)klo+(l-((u64)klo%l))+r2;
        for(u64 k=st;k<=(u64)khi;k+=l) ok[k-klo]=0; } }
    long cnt=0; for(long i=0;i<K;i++) cnt+=ok[i];
    fprintf(stderr,"joint n=%d j=%d k in [%ld,%ld] survivors=%ld\n",n,j,klo,khi,cnt);
    double t0=now(); long pt=0,nt=0;
    for(long k=klo;k<=khi;k++){ if(!ok[k-klo]) continue; big p=Q; big_mulsmall(&p,(u64)k); big_addsmall(&p,1); pt++;
      if(!p_test(&p,j)) continue;
      big N; big_add(&N,&P,&p); nt++;
      if(!mr_test(&N,pr[j])) continue; if(!mr_test(&N,pr[j+1])) continue;
      printf("%d %d %ld\n",n,j,k); fflush(stdout);
      fprintf(stderr,"n=%d hit k=%ld ptests=%ld Ntests=%ld t=%.0fs\n",n,k,pt,nt,now()-t0); return 0; }
    printf("%d %d NONE\n",n,j); fprintf(stderr,"n=%d NONE ptests=%ld Ntests=%ld t=%.0fs\n",n,pt,nt,now()-t0); return 0;
  }
  return 1;
}

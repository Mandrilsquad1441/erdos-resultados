/* Coordinator's own check of an Erdős #879 certificate (written without reading solve879.c / verify879.c).
   Certificate: N, SMALL list (p u_p) for primes p<=R=isqrt(N), BETA list (q beta_q) for large primes (others beta=0, u_q=q+beta_q),
   PAIRS (p a q).  Checks:
   (1) dual feasibility  sum_{p|m} u_p >= m  for EVERY 2<=m<=N, by a case split that covers all m:
       m has at most one prime factor q>R and then with exponent 1 (q^2>N); write m = s*q or m = s (q absent);
       - s with two distinct small primes: covered if u_p+u_p' >= N for all small p<p' (checked via the two smallest u);
       - m = p^b: u_p >= P_N(p) (largest power of p <= N);
       - m = q: u_q = q+beta_q >= q (beta >= 0);
       - m = p^b q: u_p + beta_q >= (p^b-1) q for every large prime q <= N/p^b; for beta_q=0 the right side grows with q,
         so the largest beta-0 prime q <= N/p^b is the worst one; every beta>0 prime is checked on its own.
   (2) primal: the set {1} U {p^a q : pairs} U {P_N(p): p unpaired} U {q large unpaired} is admissible
       (each prime used once; p^a q <= N; q prime > R), and its sum.
   (3) dual value 1 + sum u_p, with sum of large primes from my own Lucy-Hedgehog prime sum.  G(N) = primal iff primal = dual. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef unsigned long long u64; typedef __int128 i128; typedef unsigned __int128 u128;
static void pr128(i128 x){ char b[64]; int k=0; int neg=x<0; if(neg)x=-x; if(x==0)b[k++]='0'; while(x>0){b[k++]='0'+(int)(x%10);x/=10;} if(neg)putchar('-'); while(k)putchar(b[--k]); }
static u64 mulm(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powm(u64 a,u64 e,u64 m){ u64 r=1; a%=m; while(e){ if(e&1)r=mulm(r,a,m); a=mulm(a,a,m); e>>=1;} return r; }
static int isprime(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37};
  for(int i=0;i<12;i++){ if(n%sp[i]==0) return n==sp[i]; }
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(int i=0;i<12;i++){ u64 x=powm(sp[i],d,n); if(x==1||x==n-1) continue; int ok=0; for(int r=1;r<s;r++){ x=mulm(x,x,n); if(x==n-1){ok=1;break;} } if(!ok) return 0; }
  return 1; }
static u64 isqrt_(u64 n){ u64 r=(u64)sqrtl((long double)n); while(r*r>n) r--; while((r+1)*(r+1)<=n) r++; return r; }
/* Lucy-Hedgehog: sum of primes <= N */
static i128 primesum(u64 N){ u64 r=isqrt_(N); u64 nv=0; u64 *V=malloc(sizeof(u64)*(2*r+3)); i128 *S=malloc(sizeof(i128)*(2*r+3));
  for(u64 i=1;i<=r;i++) V[nv++]=N/i; for(u64 v=V[nv-1]-1; v>=1; v--) V[nv++]=v;
  /* index: v<=r -> idx = nv-v ; v>r -> idx = N/v - 1 */
  for(u64 i=0;i<nv;i++){ u128 v=V[i]; S[i]=(i128)(v*(v+1)/2)-1; }
  #define IDX(v) ((v)<=r ? nv-(v) : N/(v)-1)
  for(u64 p=2;p<=r;p++){ if(S[IDX(p)]==S[IDX(p-1)]) continue; i128 sp=S[IDX(p-1)]; u64 p2=p*p;
    for(u64 i=0;i<nv && V[i]>=p2;i++){ u64 v=V[i]; S[i]-= (i128)p*(S[IDX(v/p)]-sp); } }
  i128 res=S[IDX(N)]; free(V); free(S); return res; }
typedef struct { u64 q; u64 b; } qb;
static int cmpqb(const void*a,const void*b){ u64 x=((qb*)a)->q,y=((qb*)b)->q; return x<y?-1:x>y; }
static qb *B; static long nb;
static long findb(u64 q){ long lo=0,hi=nb-1; while(lo<=hi){ long m=(lo+hi)/2; if(B[m].q==q) return m; if(B[m].q<q) lo=m+1; else hi=m-1; } return -1; }
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 2;} char tag[32]; u64 N; long k; u64 gain;
  long perturb_small = argc>2 ? atol(argv[2]) : -1;  /* negative control: subtract 1 from u of the k-th small prime */
  long perturb_beta  = argc>3 ? atol(argv[3]) : -1;  /* negative control: subtract 1 from the k-th beta */
  if(fscanf(f,"%31s %llu",tag,&N)!=2||strcmp(tag,"N")) return 3;
  if(fscanf(f,"%31s %llu",tag,&gain)!=2||strcmp(tag,"GAIN")) return 3;
  u64 R=isqrt_(N);
  /* small primes by sieve */
  char *c=calloc(R+1,1); long ns=0; for(u64 i=2;i<=R;i++){ if(c[i]) continue; ns++; for(u64 j=i*i;j<=R;j+=i) c[j]=1; }
  if(fscanf(f,"%31s %ld",tag,&k)!=2||strcmp(tag,"SMALL")) return 3;
  if(k!=ns){ printf("FAIL: SMALL has %ld entries, primes<=R: %ld\n",k,ns); return 1; }
  u64 *sp=malloc(sizeof(u64)*ns), *su=malloc(sizeof(u64)*ns), *PP=malloc(sizeof(u64)*ns); u64 *idxof=calloc(R+1,sizeof(u64));
  { long t=0; for(u64 i=2;i<=R;i++) if(!c[i]) { sp[t]=i; idxof[i]=t+1; t++; } }
  for(long i=0;i<ns;i++){ u64 p,u; if(fscanf(f,"%llu %llu",&p,&u)!=2) return 3; if(p!=sp[i]){ printf("FAIL: SMALL list differs at %ld (%llu vs %llu)\n",i,p,sp[i]); return 1; } su[i]=u; }
  if(perturb_small>=0) su[perturb_small]-=1;
  if(fscanf(f,"%31s %ld",tag,&nb)!=2||strcmp(tag,"BETA")) return 3;
  B=malloc(sizeof(qb)*(nb+1)); for(long i=0;i<nb;i++){ if(fscanf(f,"%llu %llu",&B[i].q,&B[i].b)!=2) return 3; }
  if(perturb_beta>=0) B[perturb_beta].b-=1;
  qsort(B,nb,sizeof(qb),cmpqb);
  long bad=0;
  for(long i=0;i<nb;i++){ if(B[i].q<=R||B[i].q>N||!isprime(B[i].q)){ printf("FAIL: beta entry %llu not a large prime\n",B[i].q); bad++; } if(i&&B[i].q==B[i-1].q){ printf("FAIL: duplicate beta %llu\n",B[i].q); bad++; } if((long long)B[i].b<0){ printf("FAIL: negative beta\n"); bad++; } }
  /* (1) dual feasibility */
  for(long i=0;i<ns;i++){ u64 P=1; while(P<=N/sp[i]) P*=sp[i]; PP[i]=P; if(su[i]<P){ printf("VIOLATION: m=%llu (prime power) u=%llu\n",P,su[i]); bad++; } }
  u64 m1=~0ULL,m2=~0ULL; for(long i=0;i<ns;i++){ if(su[i]<m1){m2=m1;m1=su[i];} else if(su[i]<m2) m2=su[i]; }
  i128 pairslack = (i128)m1+(i128)m2-(i128)N;
  if(ns>=2 && pairslack<0){ printf("NOTE: some pair of small primes has u_p+u_p' < N; this checker does not handle that case\n"); bad++; }
  i128 minslackB=-1; long checksB=0;
  for(long i=0;i<ns;i++){ u64 p=sp[i]; for(u64 pb=p; pb<=N/(R+1); pb*=p){ u64 X=N/pb; if(X<=R) break;
      u64 q=X; while(q>R && (!isprime(q) || findb(q)>=0)) q--;
      if(q>R){ i128 sl=(i128)su[i]-(i128)(pb-1)*q; checksB++; if(sl<0){ printf("VIOLATION: m=%llu*%llu\n",pb,q); bad++; } if(minslackB<0||sl<minslackB) minslackB=sl; }
      for(long j=0;j<nb && B[j].q<=X;j++){ i128 sl=(i128)su[i]+(i128)B[j].b-(i128)(pb-1)*B[j].q; checksB++; if(sl<0){ printf("VIOLATION: m=%llu*%llu (beta)\n",pb,B[j].q); bad++; } if(sl<minslackB) minslackB=sl; }
      if(pb>N/p) break; } }
  /* (3) dual value */
  i128 PSN=primesum(N), PSR=0; for(long i=0;i<ns;i++) PSR+=sp[i];
  i128 SL=PSN-PSR; i128 D=1+SL; for(long i=0;i<ns;i++) D+=su[i]; for(long i=0;i<nb;i++) D+=B[i].b;
  /* (2) primal */
  if(fscanf(f,"%31s %ld",tag,&k)!=2||strcmp(tag,"PAIRS")) return 3;
  char *usedp=calloc(ns,1); u64 *qs=malloc(sizeof(u64)*(k+1)); i128 P=1+SL; for(long i=0;i<ns;i++) P+=PP[i];
  for(long t=0;t<k;t++){ u64 p,a,q; if(fscanf(f,"%llu %llu %llu",&p,&a,&q)!=3) return 3;
    if(p>R||!idxof[p]){ printf("FAIL: pair p=%llu not a small prime\n",p); bad++; continue; } long ip=idxof[p]-1;
    if(usedp[ip]){ printf("FAIL: p=%llu used twice\n",p); bad++; } usedp[ip]=1;
    if(q<=R||q>N||!isprime(q)){ printf("FAIL: pair q=%llu not a large prime\n",q); bad++; }
    u64 pa=1; for(u64 e=0;e<a;e++){ if(pa>N/p){ pa=N+1; break; } pa*=p; } if(a<1||pa>N||pa>N/q){ printf("FAIL: p^a q > N\n"); bad++; continue; }
    qs[t]=q; P += (i128)pa*q - q - PP[ip]; }
  for(long t=0;t<k;t++) for(long s=t+1;s<k && 0;s++); /* distinct q checked below */
  { qb *Q=malloc(sizeof(qb)*(k+1)); for(long t=0;t<k;t++){Q[t].q=qs[t];Q[t].b=0;} qsort(Q,k,sizeof(qb),cmpqb); for(long t=1;t<k;t++) if(Q[t].q==Q[t-1].q){ printf("FAIL: q=%llu used twice\n",Q[t].q); bad++; } free(Q); }
  printf("N=%llu R=%llu small=%ld beta=%ld pairs=%ld  checksB=%ld minslack(p^b*q)=",N,R,ns,nb,k,checksB); pr128(minslackB);
  printf(" minslack(two small primes)>="); pr128(pairslack); printf("\n  sum_primes<=N="); pr128(PSN);
  printf("\n  primal="); pr128(P); printf("\n  dual  ="); pr128(D); printf("\n  %s  problems=%ld\n", (P==D && bad==0) ? "CERTIFIED G(N)=primal=dual" : "NOT CERTIFIED", bad);
  return (P==D && bad==0)?0:1; }

/* coordinator's own check for #460, written without reading rough_a.c, rough_b.py, greedy_d.c, lowerbound_e.c.
   R(n) = sum of 1/a over rough a<n (no prime p<=a divides m=n-a).  With m=n-a: m=1 is rough; a prime m is rough
   iff m>a, i.e. m>n/2; a composite m is rough iff lpf(m)>a (then a<sqrt(m)).  So
   R(n) = 1/(n-1) + sum_{q prime, n/2<q<n} 1/(n-q) + sum_{m composite, n-lpf(m)<m<n} 1/(n-m).
   Totals: greedy over a=1..n-1 keeping the set of primes dividing some selected n-b (convention B also n itself);
   a is selected iff n-a has no prime in that set.  Rough a are always selected (Lemma 1), and the proper selected
   terms are >= 0, so S(n) >= R(n) + P_T(n), where P_T(n) is the proper selected sum over a <= T (it only needs the
   greedy prefix up to T).  For each block, every n with R+P_T below the best full S found gets a full greedy run.
   usage: c460 kmin kmax T */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static int *spf; static int *stamp; static long double *inv; static int *pr; static int npr;
static int NMAX;
/* full or prefix greedy; returns S (all selected) and *P (proper selected), a from 1..amax */
static long double greedy(int n, int conv, int amax, long double *P, int sid){
  long double S=0, Pp=0;
  if (conv==1){ int x=n; while(x>1){ int p=spf[x]; stamp[p]=sid; while(x%p==0) x/=p; } }
  for (int a=1; a<=amax && a<n; a++){
    int m=n-a, x=m, ok=1;
    while(x>1){ int p=spf[x]; if(stamp[p]==sid){ok=0;break;} while(x%p==0) x/=p; }
    if(!ok) continue;
    S+=inv[a]; if (m>1 && spf[m]<=a) Pp+=inv[a];
    x=m; while(x>1){ int p=spf[x]; stamp[p]=sid; while(x%p==0) x/=p; }
  }
  *P=Pp; return S;
}
int main(int argc,char**argv){
  int kmin=atoi(argv[1]), kmax=atoi(argv[2]), T=atoi(argv[3]);
  int LO=1<<kmin, HI=1<<(kmax+1); NMAX=HI;
  spf=calloc(NMAX+1,sizeof(int)); stamp=calloc(NMAX+1,sizeof(int)); inv=malloc((NMAX+1)*sizeof(long double));
  for(int i=2;i<=NMAX;i++) if(!spf[i]) for(long j=i;j<=NMAX;j+=i) if(!spf[j]) spf[j]=i;
  pr=malloc(NMAX*sizeof(int)); npr=0; for(int i=2;i<=NMAX;i++) if(spf[i]==i) pr[npr++]=i;
  for(int a=1;a<=NMAX;a++) inv[a]=1.0L/a;
  long double *R=calloc(HI,sizeof(long double));
  /* composite part */
  for(int m=4;m<HI;m++) if(spf[m]!=m) for(int a=1;a<spf[m];a++){ int n=m+a; if(n>=LO && n<HI) R[n]+=inv[a]; }
  /* m=1 and prime part */
  int lo_i=0, hi_i=0; /* primes with index in [lo_i,hi_i) satisfy n/2<q<n */
  for(int n=LO;n<HI;n++){
    while(hi_i<npr && pr[hi_i]<n) hi_i++;
    while(lo_i<npr && 2L*pr[lo_i]<=n) lo_i++;
    long double s=inv[n-1];
    for(int i=lo_i;i<hi_i;i++) s+=inv[n-pr[i]];
    R[n]+=s;
  }
  int sid=0;
  for(int k=kmin;k<=kmax;k++){
    int a0=1<<k, b0=(1<<(k+1))-1;
    long double mn=1e9, mn2=1e9, sum=0; int am=0;
    for(int n=a0;n<=b0;n++){ sum+=R[n]; if(R[n]<mn){ mn2=mn; mn=R[n]; am=n; } else if (R[n]<mn2) mn2=R[n]; }
    printf("k=%d R: min=%.12Lf at n=%d second=%.12Lf gap=%.3Le mean=%.12Lf\n",k,mn,am,mn2,mn2-mn,sum/(b0-a0+1));
    for(int conv=1;conv>=0;conv--){
      /* lower bounds */
      long double *L=malloc((b0-a0+1)*sizeof(long double)); int ibest=-1; long double Lmin=1e9;
      for(int n=a0;n<=b0;n++){ long double P; greedy(n,conv,T,&P,++sid); L[n-a0]=R[n]+P; if(L[n-a0]<Lmin){Lmin=L[n-a0]; ibest=n;} }
      /* start from the n with the smallest bound, then improve */
      long double P, best=greedy(ibest,conv,ibest-1,&P,++sid); int nbest=ibest, cand=0;
      int changed=1;
      while(changed){ changed=0;
        for(int n=a0;n<=b0;n++) if(L[n-a0]<best && n!=nbest){
          long double Pn, s=greedy(n,conv,n-1,&Pn,++sid); cand++; L[n-a0]=1e9; /* evaluated */
          if(s<best){ best=s; nbest=n; changed=1; }
        }
      }
      long double Pb; long double Sb=greedy(nbest,conv,nbest-1,&Pb,++sid);
      printf("k=%d S_%c: min=%.12Lf at n=%d (R=%.12Lf P=%.12Lf) full evaluations=%d T=%d\n",k,conv?'B':'A',Sb,nbest,R[nbest],Pb,cand+1,T);
      fflush(stdout); free(L);
    }
  }
  return 0; }

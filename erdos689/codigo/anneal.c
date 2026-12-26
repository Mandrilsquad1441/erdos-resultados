// Erdos 689: choose a_p for primes p<=n so that every x in [1,n] lies in >=2 classes. Simulated annealing on total deficit.
// usage: anneal n iters seed [T0]
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static unsigned long long rs=88172645463325252ULL;
static inline unsigned long long rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
int main(int argc,char**argv){
  int n=atoi(argv[1]); long iters=atol(argv[2]); rs^=atoll(argv[3])*0x9E3779B97F4A7C15ULL; double T0=argc>4?atof(argv[4]):0.6;
  char *sv=calloc(n+1,1); int *pr=malloc((n+1)*sizeof(int)),np=0;
  for(int i=2;i<=n;i++){ if(!sv[i]){pr[np++]=i; for(long j=(long)i*i;j<=n;j+=i) sv[j]=1;} }
  int *a=calloc(np,sizeof(int)); int *c=calloc(n+1,sizeof(int));
  long cap=0; for(int i=0;i<np;i++) cap+=(n+pr[i]-1)/pr[i];
  for(int i=0;i<np;i++){ a[i]=0; for(int x=pr[i];x<=n;x+=pr[i]) c[x]++; } // class 0 = multiples (x = p, 2p, ...)
  long D=0; for(int x=1;x<=n;x++) if(c[x]<2) D+=2-c[x];
  long best=D; int *def=malloc((n+1)*sizeof(int));
  for(long it=0; it<iters && D>0; it++){
    double T=T0*(1.0-(double)it/iters)+0.02;
    int i,p,b;
    if(rnd()%4){ // targeted: pick a deficient x, a prime, aim it at x
      int x; do{ x=1+rnd()%n; }while(c[x]>=2);
      i=rnd()%np; p=pr[i]; b=x%p;
    } else { i=rnd()%np; p=pr[i]; b=rnd()%p; }
    if(b==a[i]) continue;
    long d=0;
    for(int x=a[i]?a[i]:p;x<=n;x+=p) if(c[x]<=2) d++;       // losing a hit
    for(int x=b?b:p;x<=n;x+=p) if(c[x]<2) d--;               // gaining a hit
    if(d<=0 || (rnd()>>11)*(1.0/9007199254740992.0) < exp(-d/T)){
      for(int x=a[i]?a[i]:p;x<=n;x+=p) c[x]--;
      for(int x=b?b:p;x<=n;x+=p) c[x]++;
      a[i]=b; D+=d; if(D<best) best=D;
    }
  }
  printf("n=%d primes=%d capacity-2n=%ld final D=%ld best D=%ld\n",n,np,cap-2L*n,D,best);
  if(D==0){ char fn[64]; sprintf(fn,"cover_%d.txt",n); FILE*f=fopen(fn,"w"); for(int i=0;i<np;i++) fprintf(f,"%d %d\n",pr[i],a[i]); fclose(f);}
  return 0;
}

/* Independent counter for Erdos #104 certificates (my own code, not derived from verify_*.py).
   Points are x + y*w, w = e^{i pi/3}; |x+yw|^2 = x^2+xy+y^2.  For every non-collinear triple whose three
   sides are <= 2R, solve exactly for the circumcentre (rational in lattice coordinates, denominator
   3(a1 b2 - a2 b1)), keep it if its squared radius equals R2 exactly, and count distinct centres.
   A circle with k points is found C(k,3) times; k is recovered from that count.                   */
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static ll Q(ll x,ll y){return x*x+x*y+y*y;}
static ll gcdl(ll a,ll b){if(a<0)a=-a;if(b<0)b=-b;while(b){ll t=a%b;a=b;b=t;}return a;}
typedef struct{ll c1,c2,d;} K;
static int cmpk(const void*A,const void*B){const K*a=A,*b=B; if(a->c1!=b->c1)return a->c1<b->c1?-1:1; if(a->c2!=b->c2)return a->c2<b->c2?-1:1; if(a->d!=b->d)return a->d<b->d?-1:1; return 0;}
int main(void){
  int n; ll rn,rd,decl;
  static ll X[400],Y[400]; static char near[400][400];
  K *keys=malloc(sizeof(K)*20000000);
  while(scanf("%d %lld %lld %lld",&n,&rn,&rd,&decl)==4){
    for(int i=0;i<n;i++) scanf("%lld %lld",&X[i],&Y[i]);
    for(int i=0;i<n;i++)for(int j=0;j<n;j++) near[i][j]= (i!=j) && Q(X[j]-X[i],Y[j]-Y[i])*rd <= 4*rn;
    long nk=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(near[i][j]) for(int k=j+1;k<n;k++) if(near[i][k]&&near[j][k]){
      ll a1=X[j]-X[i],a2=Y[j]-Y[i],b1=X[k]-X[i],b2=Y[k]-Y[i];
      ll det=3*(a1*b2-a2*b1); if(det==0) continue;
      ll qa=Q(a1,a2),qb=Q(b1,b2);
      ll N1=qa*(b1+2*b2)-(a1+2*a2)*qb, N2=(2*a1+a2)*qb-(2*b1+b2)*qa;
      __int128 lhs=(__int128)Q(N1,N2)*rd, rhs=(__int128)rn*det*det;
      if(lhs!=rhs) continue;
      ll c1=X[i]*det+N1, c2=Y[i]*det+N2, d=det;
      if(d<0){c1=-c1;c2=-c2;d=-d;}
      ll g=gcdl(gcdl(c1,c2),d); keys[nk].c1=c1/g; keys[nk].c2=c2/g; keys[nk].d=d/g; nk++;
    }
    qsort(keys,nk,sizeof(K),cmpk);
    long circles=0; long hist[64]={0};
    for(long s=0;s<nk;){ long e=s; while(e<nk && !cmpk(&keys[s],&keys[e])) e++;
      long t=e-s; int k=3; while((long)k*(k-1)*(k-2)/6<t) k++;
      if((long)k*(k-1)*(k-2)/6!=t){printf("BAD triple count %ld\n",t);} circles++; if(k<64)hist[k]++; s=e; }
    printf("%d R2=%lld/%lld circles=%ld declared=%lld %s |",n,rn,rd,circles,decl,circles==decl?"OK":"MISMATCH");
    for(int k=3;k<64;k++) if(hist[k]) printf(" %d:%ld",k,hist[k]); printf("\n"); fflush(stdout);
  }
  return 0;}

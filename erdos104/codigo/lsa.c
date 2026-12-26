// Local search: ambient lattice points S (Gram [[a,b],[b,c]], squared length = Q/ s where s irrelevant),
// fixed squared radius R2 = rn/rd (in Q units). Find all centers with >=3 ambient points at Q-distance R2.
// Then simulated annealing over n-subsets maximizing #centers with >=3 selected points.
// usage: lsa rn rd n iters seed [T0] < ambient.txt   (ambient: a b c N, then N lines x y)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef long long ll; typedef __int128 i128;
static ll gcdll(ll a, ll b){ if(a<0)a=-a; if(b<0)b=-b; while(b){ll t=a%b;a=b;b=t;} return a;}
typedef struct { ll cx, cy, cd; } C3;
static int cmpc(const void*A,const void*B){const C3*a=A,*b=B; if(a->cx!=b->cx) return a->cx<b->cx?-1:1; if(a->cy!=b->cy) return a->cy<b->cy?-1:1; if(a->cd!=b->cd) return a->cd<b->cd?-1:1; return 0;}
static unsigned long long rs; static inline unsigned long long rnd(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static inline double urand(){ return (rnd()>>11)*(1.0/9007199254740992.0); }
int main(int argc,char**argv){
 if(argc<6){fprintf(stderr,"usage\n");return 1;}
 ll rn=atoll(argv[1]), rd=atoll(argv[2]); int n=atoi(argv[3]); long iters=atol(argv[4]); rs=atoll(argv[5])*2654435761ULL+12345; double T0= argc>6?atof(argv[6]):0.6;
 ll ga,gb,gc; int N; if(scanf("%lld %lld %lld %d",&ga,&gb,&gc,&N)!=4) return 1;
 ll *X=malloc(N*sizeof(ll)),*Y=malloc(N*sizeof(ll)); for(int i=0;i<N;i++) scanf("%lld %lld",&X[i],&Y[i]);
 size_t cap=1<<16,cnt=0; C3*Cs=malloc(cap*sizeof(C3));
 for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) for(int k=j+1;k<N;k++){
   ll ux=X[j]-X[i], uy=Y[j]-Y[i], vx=X[k]-X[i], vy=Y[k]-Y[i];
   ll Qu = ga*ux*ux+2*gb*ux*uy+gc*uy*uy, Qv = ga*vx*vx+2*gb*vx*vy+gc*vy*vy;
   if((double)Qu>4.0*rn/rd+1e-9 || (double)Qv>4.0*rn/rd+1e-9) continue;
   ll a11=2*(ga*ux+gb*uy), a12=2*(gb*ux+gc*uy), a21=2*(ga*vx+gb*vy), a22=2*(gb*vx+gc*vy);
   ll det=a11*a22-a12*a21; if(det==0) continue;
   ll nx = Qu*a22 - a12*Qv, ny = a11*Qv - a21*Qu;
   i128 q = (i128)ga*nx*nx + (i128)2*gb*nx*ny + (i128)gc*ny*ny; // R^2 = q/det^2
   if(q*(i128)rd != (i128)rn*(i128)det*(i128)det) continue;
   ll g=gcdll(gcdll(nx,ny),det); ll cx=nx/g, cy=ny/g, cd=det/g; if(cd<0){cx=-cx;cy=-cy;cd=-cd;}
   cx+=X[i]*cd; cy+=Y[i]*cd;
   if(cnt==cap){cap*=2;Cs=realloc(Cs,cap*sizeof(C3));} Cs[cnt++]=(C3){cx,cy,cd};
 }
 qsort(Cs,cnt,sizeof(C3),cmpc); size_t m=0; for(size_t t=0;t<cnt;t++){ if(m>0&&cmpc(&Cs[t],&Cs[m-1])==0) continue; Cs[m++]=Cs[t]; }
 // incidence lists
 int *deg=calloc(m,sizeof(int)); int **inc=malloc(m*sizeof(int*)); int *pdeg=calloc(N,sizeof(int));
 for(size_t c=0;c<m;c++){ inc[c]=malloc(N*sizeof(int)); for(int p=0;p<N;p++){ ll dx=X[p]*Cs[c].cd-Cs[c].cx, dy=Y[p]*Cs[c].cd-Cs[c].cy;
   i128 q=(i128)ga*dx*dx+(i128)2*gb*dx*dy+(i128)gc*dy*dy; if(q*(i128)rd==(i128)rn*(i128)Cs[c].cd*(i128)Cs[c].cd){ inc[c][deg[c]++]=p; pdeg[p]++; } } }
 int **pinc=malloc(N*sizeof(int*)); int *pd2=calloc(N,sizeof(int)); for(int p=0;p<N;p++) pinc[p]=malloc((pdeg[p]+1)*sizeof(int));
 for(size_t c=0;c<m;c++) for(int t=0;t<deg[c];t++){int p=inc[c][t]; pinc[p][pd2[p]++]=c;}
 fprintf(stderr,"ambient N=%d centers(>=3)=%zu\n",N,m);
 // SA
 char *sel=calloc(N,1); int *ct=calloc(m,sizeof(int)); int *in=malloc(n*sizeof(int)), *out=malloc(N*sizeof(int)); int nin=0,nout=0;
 // initial: random n
 int *perm=malloc(N*sizeof(int)); for(int i=0;i<N;i++)perm[i]=i; for(int i=N-1;i>0;i--){int j=rnd()%(i+1);int t=perm[i];perm[i]=perm[j];perm[j]=t;}
 for(int i=0;i<N;i++){ if(i<n){sel[perm[i]]=1; in[nin++]=perm[i];} else out[nout++]=perm[i]; }
 int score=0; for(int i=0;i<nin;i++){int p=in[i]; for(int t=0;t<pdeg[p];t++){int c=pinc[p][t]; ct[c]++; if(ct[c]==3) score++;}}
 int best=score; char*bsel=malloc(N); memcpy(bsel,sel,N);
 for(long it=0; it<iters; it++){
   double T = T0*(1.0 - (double)it/iters)+0.02;
   int ii=rnd()%nin, oo=rnd()%nout; int p=in[ii], q=out[oo]; int d=0;
   for(int t=0;t<pdeg[p];t++){int c=pinc[p][t]; if(ct[c]==3) d--; ct[c]--;}
   for(int t=0;t<pdeg[q];t++){int c=pinc[q][t]; ct[c]++; if(ct[c]==3) d++;}
   if(d>=0 || urand()<exp(d/T)){ in[ii]=q; out[oo]=p; sel[p]=0; sel[q]=1; score+=d; if(score>best){best=score; memcpy(bsel,sel,N);} }
   else { for(int t=0;t<pdeg[q];t++){int c=pinc[q][t]; ct[c]--;} for(int t=0;t<pdeg[p];t++){int c=pinc[p][t]; ct[c]++;} }
 }
 printf("BEST %d n=%d R2=%lld/%lld\n",best,n,rn,rd);
 printf("PTS"); for(int p=0;p<N;p++) if(bsel[p]) printf(" %lld,%lld",X[p],Y[p]); printf("\n");
 return 0; }

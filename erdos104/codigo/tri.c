// Enumerate all triples of a lattice point set (integer coords in basis with Gram G = [[a,b],[b,c]]),
// compute exact circumcenter and squared circumradius, and report for each R^2 the number of distinct centers.
// Input: stdin: a b c N then N lines x y.  Output: top R^2 values by number of circles.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll; typedef __int128 i128;
static ll gcdll(ll a, ll b){ if(a<0)a=-a; if(b<0)b=-b; while(b){ll t=a%b;a=b;b=t;} return a;}
typedef struct { ll rn, rd, cx, cy, cd; } Key;
static int cmpk(const void*A,const void*B){const Key*a=A,*b=B;
 if(a->rn!=b->rn) return a->rn<b->rn?-1:1; if(a->rd!=b->rd) return a->rd<b->rd?-1:1;
 if(a->cx!=b->cx) return a->cx<b->cx?-1:1; if(a->cy!=b->cy) return a->cy<b->cy?-1:1;
 if(a->cd!=b->cd) return a->cd<b->cd?-1:1; return 0;}
int main(int argc,char**argv){ ll ga,gb,gc; int N; if(scanf("%lld %lld %lld %d",&ga,&gb,&gc,&N)!=4) return 1;
 ll *X=malloc(N*sizeof(ll)),*Y=malloc(N*sizeof(ll)); for(int i=0;i<N;i++) scanf("%lld %lld",&X[i],&Y[i]);
 double maxR2 = argc>1? atof(argv[1]) : 1e18;
 size_t cap=1<<20, cnt=0; Key*K=malloc(cap*sizeof(Key));
 for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) for(int k=j+1;k<N;k++){
   // solve for c: 2 (pj-pi)^T G c = Q(pj)-Q(pi), same for k
   ll ux=X[j]-X[i], uy=Y[j]-Y[i], vx=X[k]-X[i], vy=Y[k]-Y[i];
   // work relative to pi: c' = c - pi; equations: 2 u^T G c' = Q(u), 2 v^T G c' = Q(v)
   ll Qu = ga*ux*ux+2*gb*ux*uy+gc*uy*uy, Qv = ga*vx*vx+2*gb*vx*vy+gc*vy*vy;
   // row u: (2(ga ux + gb uy), 2(gb ux + gc uy))
   ll a11=2*(ga*ux+gb*uy), a12=2*(gb*ux+gc*uy), a21=2*(ga*vx+gb*vy), a22=2*(gb*vx+gc*vy);
   ll det=a11*a22-a12*a21; if(det==0) continue; // collinear
   ll nx = Qu*a22 - a12*Qv, ny = a11*Qv - a21*Qu; // c' = (nx,ny)/det
   // R^2 = Q(c') = (ga nx^2 + 2gb nx ny + gc ny^2)/det^2
   i128 rn = (i128)ga*nx*nx + (i128)2*gb*nx*ny + (i128)gc*ny*ny; i128 rd=(i128)det*det;
   double r2=(double)rn/(double)rd; if(r2>maxR2) continue;
   // reduce
   ll g = gcdll(gcdll(nx,ny),det); ll cx=nx/g, cy=ny/g, cd=det/g; if(cd<0){cx=-cx;cy=-cy;cd=-cd;}
   // absolute center: cx/cd + X[i]
   cx += X[i]*cd; cy += Y[i]*cd;
   // reduce rn/rd using i128 gcd
   i128 A=rn, B=rd; while(B){i128 t=A%B;A=B;B=t;} rn/=A; rd/=A;
   if(rn > (i128)4e18 || rd > (i128)4e18) continue;
   if(cnt==cap){cap*=2;K=realloc(K,cap*sizeof(Key));}
   K[cnt++] = (Key){(ll)rn,(ll)rd,cx,cy,cd};
 }
 qsort(K,cnt,sizeof(Key),cmpk);
 // count distinct centers per R^2
 typedef struct {ll rn,rd; int c;} RC; RC*R=malloc((cnt+1)*sizeof(RC)); int nr=0;
 for(size_t t=0;t<cnt;t++){ if(t>0 && cmpk(&K[t],&K[t-1])==0) continue;
   if(nr>0 && R[nr-1].rn==K[t].rn && R[nr-1].rd==K[t].rd) R[nr-1].c++; else {R[nr].rn=K[t].rn;R[nr].rd=K[t].rd;R[nr].c=1;nr++;} }
 // print top 15
 for(int rep=0;rep<15;rep++){ int bi=-1; for(int t=0;t<nr;t++) if(R[t].c>0 && (bi<0||R[t].c>R[bi].c)) bi=t; if(bi<0)break;
   printf("%d circles  R2=%lld/%lld (%.4f)\n",R[bi].c,R[bi].rn,R[bi].rd,(double)R[bi].rn/R[bi].rd); R[bi].c=-R[bi].c; }
 return 0; }

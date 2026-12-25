/* Independent numeric check (long double) of unions of icosahedral orbits:
   builds the 120-element group I_h from a 5-fold rotation, a 3-fold rotation and -I,
   forms the point set, counts distinct squared distances (relative tol 1e-13),
   reports the smallest relative gap between distinct values and the largest spread
   inside a value class, and tests convex position by brute force over facets. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
typedef long double R;
typedef struct { R m[3][3]; } M;
static M G[200]; static int ng=0;
static M mul(M a, M b){ M c; for(int i=0;i<3;i++)for(int j=0;j<3;j++){R s=0;for(int k=0;k<3;k++)s+=a.m[i][k]*b.m[k][j];c.m[i][j]=s;} return c;}
static int same(M a, M b){ for(int i=0;i<3;i++)for(int j=0;j<3;j++) if(fabsl(a.m[i][j]-b.m[i][j])>1e-12L) return 0; return 1;}
static M rot(R ax, R ay, R az, R ang){ R n=sqrtl(ax*ax+ay*ay+az*az); ax/=n;ay/=n;az/=n; R c=cosl(ang), s=sinl(ang), t=1-c; M r;
 r.m[0][0]=t*ax*ax+c; r.m[0][1]=t*ax*ay-s*az; r.m[0][2]=t*ax*az+s*ay;
 r.m[1][0]=t*ax*ay+s*az; r.m[1][1]=t*ay*ay+c; r.m[1][2]=t*ay*az-s*ax;
 r.m[2][0]=t*ax*az-s*ay; r.m[2][1]=t*ay*az+s*ax; r.m[2][2]=t*az*az+c; return r;}
static void build_group(void){
  R phi=(1+sqrtl(5.0L))/2, pi=acosl(-1.0L);
  /* icosahedron vertices (0,±phi,±1) cyclic: 5-fold axis through (0,phi,1), 3-fold axis through (1,1,1) */
  M g[3]; g[0]=rot(0,phi,1,2*pi/5); g[1]=rot(1,1,1,2*pi/3);
  memset(&g[2],0,sizeof(M)); for(int i=0;i<3;i++) g[2].m[i][i]=-1;
  M I; memset(&I,0,sizeof(M)); for(int i=0;i<3;i++) I.m[i][i]=1;
  G[0]=I; ng=1;
  for(int a=0;a<ng;a++) for(int b=0;b<3;b++){ M c=mul(g[b],G[a]); int f=0; for(int k=0;k<ng;k++) if(same(c,G[k])){f=1;break;} if(!f){ if(ng>=200){fprintf(stderr,"group too big\n");exit(1);} G[ng++]=c; } }
}
#define MAXP 400
static R P[MAXP][3]; static int np_=0;
static void add_orbit(R x, R y, R z){
  for(int k=0;k<ng;k++){ R q[3]; for(int i=0;i<3;i++) q[i]=G[k].m[i][0]*x+G[k].m[i][1]*y+G[k].m[i][2]*z;
    int f=0; for(int j=0;j<np_;j++){ R d=0; for(int i=0;i<3;i++) d+=(q[i]-P[j][i])*(q[i]-P[j][i]); if(d<1e-20L){f=1;break;} }
    if(!f){ for(int i=0;i<3;i++) P[np_][i]=q[i]; np_++; } }
}
static int cmpR(const void*a,const void*b){ R x=*(R*)a,y=*(R*)b; return (x<y)?-1:(x>y);}
static R D[MAXP*MAXP/2];
static void report(const char*name){
  int m=0; for(int i=0;i<np_;i++)for(int j=i+1;j<np_;j++){ R s=0; for(int k=0;k<3;k++) s+=(P[i][k]-P[j][k])*(P[i][k]-P[j][k]); D[m++]=s; }
  qsort(D,m,sizeof(R),cmpR);
  R mx=D[m-1]; int cls=1; R mingap=1e9L, maxspread=0, start=D[0];
  for(int i=1;i<m;i++){ R g=(D[i]-D[i-1])/mx; if(g>1e-13L){ cls++; if(g<mingap) mingap=g; if((D[i-1]-start)/mx>maxspread) maxspread=(D[i-1]-start)/mx; start=D[i]; } }
  if((D[m-1]-start)/mx>maxspread) maxspread=(D[m-1]-start)/mx;
  R mind=D[0];
  /* convex position: p is a vertex iff the sum of the unit normals of the supporting planes through p and two other points exposes only p */
  int bad=0; R worst=1e9L;
  for(int i=0;i<np_;i++){
    R c[3]={0,0,0}; int nf=0;
    for(int j=0;j<np_;j++) if(j!=i) for(int k=j+1;k<np_;k++) if(k!=i){
      R u[3],v[3],nrm[3]; for(int t=0;t<3;t++){u[t]=P[j][t]-P[i][t]; v[t]=P[k][t]-P[i][t];}
      nrm[0]=u[1]*v[2]-u[2]*v[1]; nrm[1]=u[2]*v[0]-u[0]*v[2]; nrm[2]=u[0]*v[1]-u[1]*v[0];
      R nn=sqrtl(nrm[0]*nrm[0]+nrm[1]*nrm[1]+nrm[2]*nrm[2]); if(nn<1e-12L) continue;
      for(int t=0;t<3;t++) nrm[t]/=nn;
      int pos=0,neg=0; for(int l=0;l<np_;l++){ R s=0; for(int t=0;t<3;t++) s+=nrm[t]*(P[l][t]-P[i][t]); if(s>1e-12L)pos++; else if(s<-1e-12L)neg++; if(pos&&neg)break; }
      if(pos&&neg) continue;
      R sg=(pos>0)?-1:1; for(int t=0;t<3;t++) c[t]+=sg*nrm[t]; nf++;
    }
    R best=-1e9L; for(int l=0;l<np_;l++) if(l!=i){ R s=0; for(int t=0;t<3;t++) s+=c[t]*(P[l][t]-P[i][t]); if(s>best) best=s; }
    /* need c.(q-p) < 0 for all q != p */
    R cn=sqrtl(c[0]*c[0]+c[1]*c[1]+c[2]*c[2]);
    R marg=(cn>0)? -best/cn : -1;
    if(nf==0 || marg<=1e-10L) bad++;
    if(marg<worst) worst=marg;
  }
  printf("%s: n=%d distinct_sq_distances=%d min_rel_gap=%.3Le max_rel_spread=%.3Le min_sqdist=%.6Lf convex_bad=%d min_margin=%.3Le\n",name,np_,cls,mingap,maxspread,mind,bad,worst);
}
int main(int argc,char**argv){
  build_group();
  printf("group order %d\n",ng);
  R phi=(1+sqrtl(5.0L))/2, s5=sqrtl(5.0L);
  /* controls: Platonic/Archimedean orbits with known counts */
  np_=0; add_orbit(0,phi,1); report("control icosahedron (expect 12 points, 3)");
  np_=0; add_orbit(1,1,1); report("control dodecahedron (expect 20, 5)");
  np_=0; add_orbit(0,0,phi); report("control icosidodecahedron (expect 30, 8)");
  np_=0; add_orbit(0,1,3-phi); report("control rhombicosidodecahedron (expect 60, 17)");
  /* constructions */
  R l92=(3*s5-5)/2;
  np_=0; add_orbit(0,1,3-phi); add_orbit(1,1,1); add_orbit(0,l92*phi,l92); report("n92");
  R l102=(s5-1)/sqrtl(2.0L); np_=0; add_orbit(0,1,3-phi); add_orbit(0,l102*phi,l102); add_orbit(0,0,(s5-1)*sqrtl(2.0L)); report("n102");
  np_=0; add_orbit(1,1,3); report("n120");
  np_=0; add_orbit(1,1,3); add_orbit(0,sqrtl(3.0L)*phi,sqrtl(3.0L)); report("n132");
  R t=sqrtl(phi+2); np_=0; add_orbit(1,1,3); add_orbit(t,t,t); report("n140");
  np_=0; add_orbit(1,1,3); add_orbit(0,0,2*sqrtl(3.0L)); report("n150");
  R l180=(s5-1)/sqrtl(2.0L); np_=0; add_orbit(1,1,3); add_orbit(0,l180*(2+phi),l180); report("n180");
  return 0;
}

/* seiv.c — independent verifier for the Erdős #149 circulant census.
   Reads certificate lines "n S D B C k c_0 ... c_{m-1}" on stdin (all with the same n = argv[1]).
   Checks, from the definitions only:
    (1) D is the degree of Circ(n,S) and B = 5D^2/4 (D even) or (5D^2-2D+1)/4 (D odd);
    (2) k <= B and every colour is in [0,k);
    (3) the colouring is a strong edge colouring: two different edges with the same colour
        share no vertex and no edge of the graph joins an end of one to an end of the other;
    (4) coverage: every non-empty S in {1..floor(n/2)} either has at most B edges
        (then giving every edge its own colour is a strong colouring) or is u*S for a unit u
        and a certified S.
   Prints VERIFIED n ... or REJECT with a reason. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NMAX 64
static int n, half;
static int bound(int D){ return (D%2==0) ? (5*D*D)/4 : (5*D*D-2*D+1)/4; }
static int degree(unsigned long long S){ int D=0,d; for(d=1;d<=half;d++) if((S>>(d-1))&1ULL) D += (2*d==n)?1:2; return D; }
static unsigned char *seen;
static int gcd(int a,int b){ while(b){int t=a%b;a=b;b=t;} return a; }
static unsigned long long mult(unsigned long long S,int u){
  unsigned long long R=0; int d;
  for(d=1;d<=half;d++) if((S>>(d-1))&1ULL){ int y=(int)(((long)u*d)%n); if(2*y>n) y=n-y; R|=1ULL<<(y-1); }
  return R; }
static void fail(const char*msg,unsigned long long S){ printf("REJECT n=%d S=%llu: %s\n",n,S,msg); exit(1); }
int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: seiv n < certificates\n");return 2;}
  n=atoi(argv[1]); half=n/2; if(n<3||n>NMAX-1) return 2;
  size_t nmask=(size_t)1<<half; seen=calloc(nmask/8+1,1);
  static int nbr[NMAX][NMAX], deg[NMAX];      /* neighbour lists */
  static int inc[NMAX][NMAX], ninc[NMAX];     /* incident edge ids */
  static int A[NMAX][NMAX];
  int *colour=malloc(sizeof(int)*NMAX*NMAX), *ea=malloc(sizeof(int)*NMAX*NMAX), *eb=malloc(sizeof(int)*NMAX*NMAX);
  static int stamp[NMAX*NMAX], who[NMAX*NMAX]; /* per colour: last vertex-stamp */
  long lines=0, byD[NMAX]; double worst=0; long tot_edges=0; int maxk=0;
  memset(byD,0,sizeof byD);
  int ln; unsigned long long S; int D,B,k; char tag[8];
  while(scanf("%d %llu %d %d %7s",&ln,&S,&D,&B,tag)==5){
    if(strcmp(tag,"C")!=0) fail("unexpected tag (FAIL line or garbage)",S);
    if(ln!=n) fail("wrong n",S);
    if(S==0||S>=nmask) fail("S out of range",S);
    if(D!=degree(S)) fail("wrong degree",S);
    if(B!=bound(D)) fail("wrong bound",S);
    if(scanf("%d",&k)!=1) fail("missing k",S);
    if(k>B) fail("too many colours",S);
    /* build the graph from the definition: i~j iff circular distance in S */
    int i,j,m=0;
    for(i=0;i<n;i++){deg[i]=0;ninc[i]=0;}
    for(i=0;i<n;i++)for(j=0;j<n;j++){ int d=abs(i-j); if(n-d<d)d=n-d; A[i][j]=(i!=j)&&((S>>(d-1))&1ULL); if(A[i][j])nbr[i][deg[i]++]=j; }
    for(i=0;i<n;i++) if(deg[i]!=D) fail("degree mismatch",S);
    /* canonical edge order */
    int d,x;
    for(d=1;d<=half;d++) if((S>>(d-1))&1ULL){ int lim=(2*d==n)?n/2:n;
      for(x=0;x<lim;x++){ int y=(x+d)%n; if(!A[x][y]) fail("internal",S); ea[m]=x; eb[m]=y; inc[x][ninc[x]++]=m; inc[y][ninc[y]++]=m; m++; } }
    if(2*m!=n*D) fail("edge count",S);
    for(i=0;i<n;i++) if(ninc[i]!=D) fail("incidence count",S);
    for(i=0;i<m;i++){ if(scanf("%d",&colour[i])!=1) fail("missing colours",S); if(colour[i]<0||colour[i]>=k) fail("colour out of range",S); }
    /* strong condition: for every vertex v, let M(v) = edges incident to v or to a neighbour of v ... 
       equivalently: for every vertex u and every w in N[u] (closed), an edge at u and a different edge at w have different colours. */
    for(i=0;i<n;i++){
      /* edges at u=i: stamp colours */
      int a,b;
      for(a=0;a<D;a++){ int e=inc[i][a]; int c=colour[e];
        if(stamp[c]==i+1 && who[c]!=e) fail("two edges of one colour at a vertex",S);
        stamp[c]=i+1; who[c]=e; }
      for(a=0;a<deg[i];a++){ int w=nbr[i][a];
        for(b=0;b<D;b++){ int f=inc[w][b]; int c=colour[f];
          if(stamp[c]==i+1 && who[c]!=f) fail("two edges of one colour joined by an edge",S); } }
      for(a=0;a<D;a++) stamp[colour[inc[i][a]]]=0;
    }
    { int uu; for(uu=1;uu<n;uu++) if(gcd(uu,n)==1){ unsigned long long R=mult(S,uu); seen[R>>3]|=(unsigned char)(1u<<(R&7)); } }
    lines++; byD[D]++; tot_edges+=m; if(k>maxk)maxk=k;
    if(D>=4){ double r=(double)k/((double)D*D); if(r>worst)worst=r; }
  }
  /* coverage: every non-trivial set must lie in the orbit (under units) of a certified set */
  int units[NMAX], nu=0, u; for(u=1;u<n;u++) if(gcd(u,n)==1) units[nu++]=u;
  long trivial_sets=0, nontrivial_sets=0, ncls=0; unsigned long long T;
  long clsD[NMAX]; memset(clsD,0,sizeof clsD);
  for(T=1;T<nmask;T++){
    int DD=degree(T); int m=n*DD/2;
    if(m<=bound(DD)){ trivial_sets++; continue; }
    nontrivial_sets++;
    if(!((seen[T>>3]>>(T&7))&1)) fail("uncovered connection set",T);
    unsigned long long best=T;
    for(u=0;u<nu;u++){ unsigned long long R=mult(T,units[u]); if(R<best){best=R;break;} }
    if(best==T){ ncls++; clsD[DD]++; }
  }
  printf("VERIFIED n=%d sets=%llu trivial_sets=%ld nontrivial_sets=%ld nontrivial_classes=%ld certificates=%ld edges_coloured=%ld max_k=%d max_k/D^2(D>=4)=%.4f",
         n,(unsigned long long)(nmask-1),trivial_sets,nontrivial_sets,ncls,lines,tot_edges,maxk,worst);
  printf(" byD:"); for(u=1;u<NMAX;u++) if(clsD[u]) printf(" %d:%ld",u,clsD[u]); printf("\n");
  if(lines!=ncls) printf("NOTE n=%d: %ld certificate lines vs %ld nontrivial classes\n",n,lines,ncls);
  return 0;
}

// Independent verifier of Tuza certificates for circulant graphs (program 2).
// Reads lines "n S P k a,b,c ... C j u,v ..." on stdin (one fixed n per run, given as argv[1]).
// Checks: every listed triangle is a triangle of Circ(n,S); triangles pairwise edge-disjoint;
// every C-pair is an edge; G minus C has no triangle; j <= 2k;
// if j == 2k > 0: computes the triangle components (triangles sharing an edge) and checks that each is a K4 (4 triangles
// on 4 vertices) or a K5 (10 triangles on 5 vertices) with #K4 + 2 #K5 = k, which proves tau = 2 nu exactly (EQUALITY);
// otherwise the line is reported as UNDETERMINED;
// and that every nonempty S' subset of {1..floor(n/2)} is equivalent (x -> u x, u unit mod n) to a verified S.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
static int n,h; static u64 adj[64]; static unsigned char usedE[64][64];
static unsigned char *seen;
static int g(int a,int b){return b?g(b,a%b):a;}
static int dist(int i,int j){int d=i>j?i-j:j-i; return d<n-d?d:n-d;}
static char *line; 
int main(int argc,char**argv){
  n=atoi(argv[1]); h=n/2; size_t cap=1<<22; line=malloc(cap);
  seen=calloc((size_t)1<<h,1); long nl=0,tf=0,eq=0,eqproved=0,undet=0; long sumP=0,sumC=0;
  while(fgets(line,cap,stdin)){
    char *p=line; int nn=strtol(p,&p,10); unsigned long S=strtoul(p,&p,10);
    if(nn!=n||S==0||S>=(1ul<<h)){fprintf(stderr,"bad header\n");return 2;}
    while(*p==' ')p++; if(*p!='P'){fprintf(stderr,"REJECT (no certificate) n=%d S=%lu\n",n,S);return 3;} p++;
    for(int i=0;i<n;i++){adj[i]=0;for(int j=0;j<n;j++){usedE[i][j]=0; if(i!=j&&((S>>(dist(i,j)-1))&1))adj[i]|=1ULL<<j;}}
    int k=strtol(p,&p,10);
    for(int t=0;t<k;t++){int a=strtol(p,&p,10); if(*p!=',')return 4; p++; int b=strtol(p,&p,10); if(*p!=',')return 4; p++; int c=strtol(p,&p,10);
      if(a<0||b<0||c<0||a>=n||b>=n||c>=n||a==b||a==c||b==c){fprintf(stderr,"REJECT vertices\n");return 5;}
      if(!((adj[a]>>b)&1)||!((adj[a]>>c)&1)||!((adj[b]>>c)&1)){fprintf(stderr,"REJECT not a triangle n=%d S=%lu\n",n,S);return 5;}
      if(usedE[a][b]||usedE[a][c]||usedE[b][c]){fprintf(stderr,"REJECT edge reused n=%d S=%lu\n",n,S);return 5;}
      usedE[a][b]=usedE[b][a]=usedE[a][c]=usedE[c][a]=usedE[b][c]=usedE[c][b]=1;}
    while(*p==' ')p++; if(*p!='C')return 6; p++;
    int j=strtol(p,&p,10);
    for(int t=0;t<j;t++){int a=strtol(p,&p,10); if(*p!=',')return 6; p++; int b=strtol(p,&p,10);
      if(a<0||b<0||a>=n||b>=n||a==b||!((adj[a]>>b)&1)){fprintf(stderr,"REJECT cover pair not an edge (or repeated) n=%d S=%lu\n",n,S);return 7;}
      adj[a]&=~(1ULL<<b); adj[b]&=~(1ULL<<a);}
    for(int a=0;a<n;a++){u64 na=adj[a]>>(a+1)<<(a+1); while(na){int b=__builtin_ctzll(na);na&=na-1; if(adj[a]&adj[b]){fprintf(stderr,"REJECT triangle survives n=%d S=%lu\n",n,S);return 8;}}}
    if(j>2*k){fprintf(stderr,"REJECT |C|>2|P| n=%d S=%lu\n",n,S);return 9;}
    if(k>0&&j==2*k){ // is tau=2nu exactly? yes if every triangle component is a K4 or a K5 and #K4+2#K5=k
      for(int i=0;i<n;i++){adj[i]=0;for(int q=0;q<n;q++) if(i!=q&&((S>>(dist(i,q)-1))&1))adj[i]|=1ULL<<q;}
      static int ta[20000],tb[20000],tc[20000],par[20000]; int nt=0;
      for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)if((adj[a]>>b)&1)for(int c=b+1;c<n;c++)if(((adj[a]>>c)&1)&&((adj[b]>>c)&1)){ta[nt]=a;tb[nt]=b;tc[nt]=c;par[nt]=nt;nt++;}
      static int own[64][64]; for(int a=0;a<n;a++)for(int b=0;b<n;b++)own[a][b]=-1;
      for(int t=0;t<nt;t++){int e[3][2]={{ta[t],tb[t]},{ta[t],tc[t]},{tb[t],tc[t]}};
        for(int q=0;q<3;q++){int o=own[e[q][0]][e[q][1]]; if(o<0)own[e[q][0]][e[q][1]]=t; else {int x=t,y=o; while(par[x]!=x)x=par[x]; while(par[y]!=y)y=par[y]; if(x!=y)par[x]=y;}}}
      static u64 cv[20000]; static int cn[20000]; for(int t=0;t<nt;t++){cv[t]=0;cn[t]=0;}
      for(int t=0;t<nt;t++){int x=t; while(par[x]!=x)x=par[x]; cv[x]|=(1ULL<<ta[t])|(1ULL<<tb[t])|(1ULL<<tc[t]); cn[x]++;}
      int k4=0,k5=0,other=0; for(int t=0;t<nt;t++)if(cn[t]){int sz=__builtin_popcountll(cv[t]); if(sz==4&&cn[t]==4)k4++; else if(sz==5&&cn[t]==10)k5++; else other++;}
      if(other==0&&k4+2*k5==k){ printf("EQUALITY n=%d S=%lu nu=%d tau=%d: triangles form %d edge-disjoint K4 and %d K5\n",n,S,k,j,k4,k5); eqproved++; }
      else { printf("UNDETERMINED n=%d S=%lu |P|=%d |C|=%d (components: %d K4, %d K5, %d other)\n",n,S,k,j,k4,k5,other); undet++; }
    }
    seen[S]=1; nl++; if(k==0)tf++; if(j==2*k&&k>0)eq++; sumP+=k; sumC+=j;
  }
  // coverage
  int un[64],nu=0; for(int u=1;u<n;u++)if(g(u,n)==1)un[nu++]=u;
  unsigned long miss=0;
  for(unsigned long S=1;S<(1ul<<h);S++){ int okk=seen[S];
    for(int i=0;i<nu&&!okk;i++){unsigned long T=0; for(int d=1;d<=h;d++)if((S>>(d-1))&1){int x=(d*un[i])%n; if(x>n-x)x=n-x; T|=1ul<<(x-1);} if(seen[T])okk=1;}
    if(!okk)miss++; }
  if(miss){fprintf(stderr,"REJECT coverage: %lu connection sets not covered (n=%d)\n",miss,n);return 10;}
  printf("n=%d VERIFIED: %ld certificates cover all %lu nonempty connection sets; triangle-free %ld; certificates with |C|=2|P|>0: %ld; sum|P|=%ld sum|C|=%ld; strict certificates (|C|<2|P|): %ld; equality proved (K4/K5 blocks): %ld; undetermined: %ld\n",n,nl,(1ul<<h)-1,tf,eq,sumP,sumC,nl-tf-eq,eqproved,undet);
  return 0;
}

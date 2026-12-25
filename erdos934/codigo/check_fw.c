// Independent checker (Floyd-Warshall on an explicit matrix). Usage: check_fw file D t
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); int D=atoi(argv[2]),t=atoi(argv[3]); char line[256]; int n=-1,m=-1,cnt=0; int *eu=0,*ev=0; unsigned char *dm=0; int *deg=0;
  while(fgets(line,sizeof line,f)){ if(line[0]=='#'||line[0]=='\n')continue; int a,b; if(sscanf(line,"%d %d",&a,&b)!=2)continue;
    if(n<0){ n=a;m=b; eu=malloc(sizeof(int)*m); ev=malloc(sizeof(int)*m); dm=malloc((size_t)n*n); memset(dm,100,(size_t)n*n); deg=calloc(n,sizeof(int)); for(int i=0;i<n;i++)dm[(size_t)i*n+i]=0; continue; }
    if(cnt>=m||a<0||b<0||a>=n||b>=n||a==b){printf("FAIL bad edge\n");return 1;}
    if(dm[(size_t)a*n+b]==1){printf("FAIL multi-edge\n");return 1;}
    dm[(size_t)a*n+b]=dm[(size_t)b*n+a]=1; deg[a]++;deg[b]++; eu[cnt]=a;ev[cnt]=b;cnt++; }
  if(cnt!=m){printf("FAIL count\n");return 1;}
  int md=0; for(int i=0;i<n;i++) if(deg[i]>md)md=deg[i]; if(md>D){printf("FAIL degree %d\n",md);return 1;}
  for(int k=0;k<n;k++)for(int i=0;i<n;i++){ int dik=dm[(size_t)i*n+k]; if(dik>=100)continue; for(int j=0;j<n;j++){ int s=dik+dm[(size_t)k*n+j]; if(s<dm[(size_t)i*n+j])dm[(size_t)i*n+j]=s; } }
  long hist[8]={0}; int worst=0;
  for(int i=0;i<m;i++)for(int j=i+1;j<m;j++){ int a=eu[i],b=ev[i],c=eu[j],e=ev[j]; int x=dm[(size_t)a*n+c],y=dm[(size_t)a*n+e],z=dm[(size_t)b*n+c],w=dm[(size_t)b*n+e];
    int mn=x<y?x:y; if(z<mn)mn=z; if(w<mn)mn=w; if(mn>worst)worst=mn; hist[mn>7?7:mn]++; }
  printf("%s n=%d edges=%d maxdeg=%d max_min_endpoint_dist=%d hist:",worst<=t-1?"OK":"FAIL",n,m,md,worst); for(int i=0;i<8;i++)if(hist[i])printf(" %d:%ld",i,hist[i]); printf("\n");
  return worst<=t-1?0:1; }

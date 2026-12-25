/* Programa B (Erdos #568): recuento ETIQUETADO, independiente del programa A.
   Enumera los 2^C(n,2) grafos etiquetados de orden n (3<=n<=7) con mascaras de bits.
   Bloques por fuerza bruta (subconjuntos no separables maximales), sin DFS.
   Uso: ./censoB n                                                            */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n; static unsigned adj[8];
#define PC(x) __builtin_popcount(x)
static int conn(unsigned S){ if(!S) return 1; unsigned r=S&-S, f=r; while(f){ int v=__builtin_ctz(f); f&=f-1; unsigned nw=adj[v]&S&~r; r|=nw; f|=nw; } return r==S; }
static int comps(unsigned S){ int c=0; while(S){ unsigned r=S&-S, f=r; while(f){ int v=__builtin_ctz(f); f&=f-1; unsigned nw=adj[v]&S&~r; r|=nw; f|=nw; } S&=~r; c++; } return c; }
static int edges(unsigned S){ int e=0; for(int v=0;v<n;v++) if(S>>v&1) e+=PC(adj[v]&S); return e/2; }
static int nonsep(unsigned S){ int k=PC(S); if(k<2) return 0; if(!conn(S)) return 0; if(k==2) return 1; for(int v=0;v<n;v++) if(S>>v&1) if(!conn(S&~(1u<<v))) return 0; return 1; }
static int k4sub(unsigned S){ int k=PC(S); if(k<6||edges(S)!=k+2) return 0; int m[8][8]; memset(m,0,sizeof m); int d[8]; int c3=0,c2=0;
  for(int v=0;v<n;v++) if(S>>v&1){ d[v]=PC(adj[v]&S); if(d[v]==3)c3++; else if(d[v]==2)c2++; else return 0; for(int w=0;w<n;w++) if((adj[v]&S)>>w&1) m[v][w]=1; }
  if(c3!=4) return 0; unsigned live=S;
  for(int v=0;v<n;v++) if((S>>v&1)&&d[v]==2){ int a=-1,b=-1; for(int w=0;w<n;w++) if((live>>w&1)&&w!=v&&m[v][w]){ if(m[v][w]==2){a=b=w;} else if(a<0)a=w; else b=w; }
      if(a<0||b<0||a==b) return 0; m[v][a]=m[a][v]=0; m[v][b]=m[b][v]=0; m[a][b]++; m[b][a]++; live&=~(1u<<v); }
  for(int v=0;v<n;v++) if(live>>v&1) for(int w=0;w<n;w++) if((live>>w&1)&&w!=v&&m[v][w]!=1) return 0; return 1; }
static int bip2(unsigned S){ for(unsigned A=S;;A=(A-1)&S){ unsigned B=S&~A; int ok=1; for(int v=0;v<n&&ok;v++){ if(A>>v&1){ if(adj[v]&A) ok=0; else if(PC(adj[v]&S)>2) ok=0; } else if(B>>v&1){ if(adj[v]&B) ok=0; } } if(ok) return 1; if(!A) break; } return 0; }
static int blockok(unsigned S){ int k=PC(S), e=edges(S); if(e<=k+1) return 1;
  for(int x=0;x<n;x++) if(S>>x&1){ unsigned T=S&~(1u<<x); if(edges(T)==PC(T)-comps(T)) return 1; }
  if(k4sub(S)) return 1; if(bip2(S)) return 1; return 0; }
static int tw2(unsigned live, unsigned a[8]){ if(!live) return 1; for(int v=0;v<n;v++) if(live>>v&1){ unsigned nb=a[v]&live; if(PC(nb)<=2){ unsigned b[8]; memcpy(b,a,sizeof b);
      if(PC(nb)==2){ int x=__builtin_ctz(nb), y=__builtin_ctz(nb&(nb-1)); b[x]|=1u<<y; b[y]|=1u<<x; } if(tw2(live&~(1u<<v),b)) return 1; } } return 0; }
typedef struct { int e; char deg[8]; int tri; int tw; long cnt; } Sig; static Sig sg[4096]; static int nsg=0;
static int cmp(const void*a,const void*b){ const Sig*x=a,*y=b; if(x->e!=y->e) return x->e-y->e; int c=strcmp(x->deg,y->deg); if(c) return c; if(x->tri!=y->tri) return x->tri-y->tri; return x->tw-y->tw; }
int main(int argc,char**argv){ n=atoi(argv[1]); int pa[21],pb[21],np=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++){ pa[np]=i; pb[np]=j; np++; }
  unsigned full=(1u<<n)-1; long con=0,eleg=0,op=0,op2=0,op2tw=0;
  for(unsigned long g=0; g<(1ul<<np); g++){ for(int v=0;v<n;v++) adj[v]=0; for(int k=0;k<np;k++) if(g>>k&1){ adj[pa[k]]|=1u<<pb[k]; adj[pb[k]]|=1u<<pa[k]; }
    if(!conn(full)) continue; con++;
    int ok=1; for(unsigned S=1;S<=full&&ok;S++){ int k=PC(S); if(k>=3&&edges(S)>2*k-3) ok=0; } if(!ok) continue; eleg++;
    unsigned bl[16]; int nb=0; int cert=1;
    for(int k=n;k>=2;k--) for(unsigned S=1;S<=full;S++) if(PC(S)==k){ int sub=0; for(int i=0;i<nb;i++) if((S&bl[i])==S) sub=1; if(sub) continue; if(nonsep(S)) bl[nb++]=S; }
    for(int i=0;i<nb;i++) if(!blockok(bl[i])) cert=0;
    if(cert) continue; op++; if(nb!=1) continue; op2++;
    int t=tw2(full,adj); if(t) op2tw++;
    Sig s; s.e=edges(full); int d[8]; for(int v=0;v<n;v++) d[v]=PC(adj[v]); for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(d[j]<d[i]){int x=d[i];d[i]=d[j];d[j]=x;}
    for(int v=0;v<n;v++) s.deg[v]='0'+d[v]; s.deg[n]=0; s.tri=0; for(int a=0;a<n;a++) for(int b=a+1;b<n;b++) for(int c=b+1;c<n;c++) if((adj[a]>>b&1)&&(adj[a]>>c&1)&&(adj[b]>>c&1)) s.tri++; s.tw=t; s.cnt=1;
    int f=-1; for(int i=0;i<nsg;i++) if(cmp(&sg[i],&s)==0){f=i;break;} if(f<0) sg[nsg++]=s; else sg[f].cnt++; }
  printf("n=%d etiquetados: con=%ld eleg=%ld open=%ld open2c=%ld open2c_tw2=%ld\n",n,con,eleg,op,op2,op2tw);
  qsort(sg,nsg,sizeof(Sig),cmp); for(int i=0;i<nsg;i++) printf("FIRMA %d %s %d %d %ld\n",sg[i].e,sg[i].deg,sg[i].tri,sg[i].tw,sg[i].cnt); return 0; }

// verB.c : independent global Q3 detector.
// Uses: Q3 = K_{4,4} minus a perfect matching. G contains Q3 iff there are a 4-set
// X = {x0,x1,x2,x3} and distinct y0..y3 outside X with y_i adjacent to every x_j, j != i,
// i.e. a system of distinct representatives of T_i = N(X \ {x_i}) \ X.
// Checks every 4-subset X; SDR by Hall's condition on the 15 nonempty subfamilies.
// Input: file "n m" then m lines "u v" (0-based). Prints PASS (Q3-free) or a Q3 found.
// Also validates: simple graph, vertex range, no duplicate edge, stated m.
// Build: cc -O2 -o verB verB.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 128
typedef struct { uint64_t w[2]; } S;
static S adj[MAXN];
static int n;
static inline S sand(S a, S b){ S r={{a.w[0]&b.w[0], a.w[1]&b.w[1]}}; return r; }
static inline S sor(S a, S b){ S r={{a.w[0]|b.w[0], a.w[1]|b.w[1]}}; return r; }
static inline S sandnot(S a, S b){ S r={{a.w[0]&~b.w[0], a.w[1]&~b.w[1]}}; return r; }
static inline int spop(S a){ return __builtin_popcountll(a.w[0])+__builtin_popcountll(a.w[1]); }
static inline int sget(S a,int i){ return (a.w[i>>6]>>(i&63))&1; }
static inline void sset(S*a,int i){ a->w[i>>6]|=1ULL<<(i&63); }
static inline int sfirst(S a){ if(a.w[0]) return __builtin_ctzll(a.w[0]); if(a.w[1]) return 64+__builtin_ctzll(a.w[1]); return -1; }

// returns 1 and fills y if an SDR exists (brute force over small candidate lists after Hall check)
static int sdr(S T[4], int y[4]){
  for(int mask=1; mask<16; mask++){
    S u={{0,0}}; int k=0;
    for(int i=0;i<4;i++) if(mask>>i&1){ u=sor(u,T[i]); k++; }
    if(spop(u)<k) return 0;
  }
  // Hall holds, so an SDR exists; find one explicitly (for reporting)
  for(int a=0;a<n;a++) if(sget(T[0],a))
   for(int b=0;b<n;b++) if(b!=a && sget(T[1],b))
    for(int c=0;c<n;c++) if(c!=a&&c!=b && sget(T[2],c))
     for(int d=0;d<n;d++) if(d!=a&&d!=b&&d!=c && sget(T[3],d)){ y[0]=a;y[1]=b;y[2]=c;y[3]=d; return 1; }
  fprintf(stderr,"internal error: Hall holds but no SDR found\n"); exit(9);
}

int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage: verB graph.txt\n");return 1;}
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 1;}
  int m; if(fscanf(f,"%d %d",&n,&m)!=2){fprintf(stderr,"bad header\n");return 1;}
  if(n<1||n>MAXN){fprintf(stderr,"n out of range\n");return 1;}
  memset(adj,0,sizeof adj);
  int cntE=0;
  for(int k=0;k<m;k++){ int u,v; if(fscanf(f,"%d %d",&u,&v)!=2){fprintf(stderr,"short file\n");return 1;}
    if(u<0||v<0||u>=n||v>=n){fprintf(stderr,"vertex out of range\n");return 1;}
    if(u==v){fprintf(stderr,"loop\n");return 1;}
    if(sget(adj[u],v)){fprintf(stderr,"duplicate edge %d %d\n",u,v);return 1;}
    sset(&adj[u],v); sset(&adj[v],u); cntE++; }
  int extra; if(fscanf(f,"%d",&extra)==1){fprintf(stderr,"trailing data\n");return 1;}
  fclose(f);
  long long checked=0;
  for(int a=0;a<n;a++) for(int b=a+1;b<n;b++){
    S ab=sand(adj[a],adj[b]);
    for(int c=b+1;c<n;c++){
      S abc=sand(ab,adj[c]);      // T for x=d
      S ac=sand(adj[a],adj[c]), bc=sand(adj[b],adj[c]);
      for(int d=c+1;d<n;d++){
        checked++;
        S X={{0,0}}; sset(&X,a); sset(&X,b); sset(&X,c); sset(&X,d);
        S T[4];
        T[0]=sandnot(sand(bc,adj[d]),X);   // excludes a
        T[1]=sandnot(sand(ac,adj[d]),X);   // excludes b
        T[2]=sandnot(sand(ab,adj[d]),X);   // excludes c
        T[3]=sandnot(abc,X);               // excludes d
        if(!spop(T[0])||!spop(T[1])||!spop(T[2])||!spop(T[3])) continue;
        int y[4];
        if(sdr(T,y)){
          printf("Q3 FOUND: X = %d %d %d %d ; Y = %d %d %d %d (y_i not matched to x_i)\n",a,b,c,d,y[0],y[1],y[2],y[3]);
          printf("n=%d m=%d\n",n,cntE);
          return 2;
        }
      }
    }
  }
  printf("PASS n=%d m=%d Q3-free (4-sets checked: %lld)\n",n,cntE,checked);
  return 0;
}

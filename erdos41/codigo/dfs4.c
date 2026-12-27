// Alternating-ends DFS for short B_3 rulers with a ladder over the span L.
// usage: dfs4 k Lstart Lstop totalsecs perLsecs outfile
// For L = Lstart, Lstart-1, ..., Lstop: depth-first search (marks placed alternately next to the left end and
// next to the right end, smallest gaps first) for a k-mark B_3 ruler containing 0 and L; at most perLsecs per L.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#define KM 64
static const int A[]={0,0,1,4,11,23,45,82,129,208,309,445}; // A227358(1..11)
static int minspan(int m){ return m<=11?A[m]:445; }
static int k,L; static int S[KM],ns; static unsigned char *used; static int *stack; static int sp;
static long nodes; static int found; static int sol[KM]; static int stop; static struct timespec tL; static double perL;
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+1e-9*t.tv_nsec; }
static double tstart;
static int try_add(int x){ int sp0=sp;
  #define PUT(v) { int vv=(v); if(used[vv]) goto fail; used[vv]=1; stack[sp++]=vv; }
  PUT(3*x);
  for(int i=0;i<ns;i++){ int y=S[i]; PUT(2*x+y); PUT(x+2*y); for(int j=i+1;j<ns;j++) PUT(x+y+S[j]); }
  S[ns++]=x; return 1;
  fail: while(sp>sp0) used[stack[--sp]]=0; return 0; }
static void undo(int sp0){ while(sp>sp0) used[stack[--sp]]=0; ns--; }
static void rec(int lo,int hi,int rem,int side){
  if(found||stop) return;
  if(rem==0){ found=1; memcpy(sol,S,sizeof(int)*ns); return; }
  if(((++nodes)&0x3FFFF)==0 && now()-tstart>perL){ stop=1; return; }
  if(hi-lo < minspan(rem+2)) return;
  if(side==0){ int maxx = hi - minspan(rem+1);
    for(int x=lo+1;x<=maxx && !found && !stop;x++){ int sp0=sp; if(!try_add(x)) continue; rec(x,hi,rem-1,1); undo(sp0); }
  } else { int minx = lo + minspan(rem+1);
    for(int x=hi-1;x>=minx && !found && !stop;x--){ int sp0=sp; if(!try_add(x)) continue; rec(lo,x,rem-1,0); undo(sp0); }
  }
}
static int cmp(const void*p,const void*q){return *(int*)p-*(int*)q;}
int main(int argc,char**argv){
  k=atoi(argv[1]); int L0=atoi(argv[2]), L1=atoi(argv[3]); double secs=atof(argv[4]); perL=atof(argv[5]); const char*out=argv[6];
  used=calloc(3*L0+8,1); stack=malloc(sizeof(int)*KM*KM*KM); double T0=now(); int best=-1;
  for(L=L0;L>=L1 && now()-T0<secs;L--){
    memset(used,0,3*L0+8); sp=0; ns=0; found=0; stop=0; nodes=0; tstart=now();
    try_add(0); if(!try_add(L)) continue;
    rec(0,L,k-2,0);
    if(found){ qsort(sol,k,sizeof(int),cmp); best=L;
      FILE*f=fopen(out,"a"); fprintf(f,"%d %d :",k,L); for(int j=0;j<k;j++)fprintf(f," %d",sol[j]); fprintf(f,"\n"); fclose(f);
      fprintf(stderr,"k=%d span=%d t=%.0f nodes=%ld\n",k,L,now()-T0,nodes); }
    else if(!stop) fprintf(stderr,"k=%d L=%d EXHAUSTED (no ruler with both ends) nodes=%ld\n",k,L,nodes);
  }
  fprintf(stderr,"done k=%d best=%d\n",k,best); return 0;
}

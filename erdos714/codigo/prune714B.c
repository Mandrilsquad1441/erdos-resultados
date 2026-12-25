#include "gtools.h"
#include <stdlib.h>
#include "good714B.h"
static int RB = -1;
static unsigned long long nfinB = 0;
int prune714B(graph *g, int n, int maxn){
  if (RB < 0){ char *s = getenv("R714"); if(!s){fprintf(stderr,"set R714\n"); exit(1);} RB = atoi(s);} 
  if (n < 2*RB) return 0;
  static unsigned char a[64][64];
  for (int i=0;i<n;i++) for (int j=0;j<n;j++) a[i][j] = ISELEMENT(GRAPHROW(g,i,1), j) ? 1 : 0;
  int ok = goodB(a, n, RB);
  if (ok && n == maxn) nfinB++;
  return !ok;
}
void summ714B(nauty_counter nout, double cpu){
  fprintf(stderr, ">S methodB r=%d final good = %llu, output = %llu, cpu=%.2f\n", RB, nfinB, (unsigned long long)nout, cpu);
}

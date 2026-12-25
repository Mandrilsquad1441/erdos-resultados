/* Standalone filter: reads graph6 lines on stdin (own parser), prints the
   lines that are good for (r, n-2r) by method B.  Usage: filterB r */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "good714B.h"
int main(int argc, char **argv){
  int r = atoi(argv[1]);
  static char line[4096]; static unsigned char a[64][64];
  unsigned long long nin = 0, nout = 0;
  while (fgets(line, sizeof line, stdin)){
    int len = strlen(line); while (len && (line[len-1]=='\n'||line[len-1]=='\r')) line[--len]=0;
    if (!len) continue;
    const unsigned char *p = (const unsigned char*)line;
    int n = p[0] - 63; p++;               /* n <= 62 */
    memset(a, 0, sizeof a);
    int bitpos = 0;                        /* upper triangle, column-wise: (0,1),(0,2),(1,2),(0,3),... */
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++){
      int byte = bitpos / 6, off = 5 - bitpos % 6;
      if (((p[byte] - 63) >> off) & 1){ a[i][j] = a[j][i] = 1; }
      bitpos++;
    }
    nin++;
    if (goodB(a, n, r)){ nout++; puts(line); }
  }
  fprintf(stderr, "filterB r=%d: read %llu, good %llu\n", r, nin, nout);
  return 0;
}

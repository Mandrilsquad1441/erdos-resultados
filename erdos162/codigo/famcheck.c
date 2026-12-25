// Exhaustive check of the String Lemma *as proved*: for every 2-coloured string of
// length t (edge i<j gets colour c_i) and s = floor(t/D), D = 1 - sqrt(a) + sqrt(1-a),
// one of the four explicit sets {all R, all B, X1 = R + last k blues, X2 = B + last k' reds}
// has size >= s and is alpha-poor (<= a*C(|X|,2) edges of some colour).
// alpha = num/den rational; s computed exactly: s = max{s : D*s <= t} via long double with
// an exactness guard (we also print cases where |D*s - t| < 1e-9).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static long an, ad; static int t;
static int poor(long bad, long sz){ return bad*ad*2 <= an*sz*(sz-1); } // bad <= a*sz(sz-1)/2
int main(int argc, char**argv){
  t = atoi(argv[1]); an = atol(argv[2]); ad = atol(argv[3]);
  long double a = (long double)an/ad;
  long double D = 1.0L - sqrtl(a) + sqrtl(1.0L - a);
  int s = (int)floorl((long double)t / D + 1e-12L);
  while ((long double)D*(s+1) <= (long double)t + 1e-12L) s++;
  while (s>0 && (long double)D*s > (long double)t + 1e-12L) s--;
  int nearly = fabsl(D*s - t) < 1e-9L;
  long fails = 0, n = 0;
  for (unsigned long c = 0; c < (1UL<<t); c++) { // bit i = 1 means position i is B (positions 0..t-1)
    n++;
    int rho = 0, beta = 0;
    for (int i=0;i<t;i++) if ((c>>i)&1) beta++; else rho++;
    if (rho >= s || beta >= s) continue;
    int k = s - rho, kp = s - beta;
    // X1 = all R + last k blues ; count blue edges
    {
      long bad=0; int cntB=0; // scan from the end
      int inX[64]; int seenB=0;
      for (int i=t-1;i>=0;i--){ int isB=(c>>i)&1; if(isB){ inX[i] = (seenB<k); seenB++; } else inX[i]=1; }
      int after=0;
      for (int i=t-1;i>=0;i--){ if(!inX[i]) continue; if((c>>i)&1) bad+=after; after++; }
      (void)cntB;
      if (after != s) { printf("size bug\n"); return 1; }
      if (poor(bad, s)) continue;
    }
    {
      long bad=0; int inX[64]; int seenR=0;
      for (int i=t-1;i>=0;i--){ int isR=!((c>>i)&1); if(isR){ inX[i] = (seenR<kp); seenR++; } else inX[i]=1; }
      int after=0;
      for (int i=t-1;i>=0;i--){ if(!inX[i]) continue; if(!((c>>i)&1)) bad+=after; after++; }
      if (after != s) { printf("size bug2\n"); return 1; }
      if (poor(bad, s)) continue;
    }
    fails++;
    if (fails <= 3) { printf("FAIL t=%d a=%ld/%ld s=%d string=",t,an,ad,s); for(int i=0;i<t;i++) putchar(((c>>i)&1)?'B':'R'); putchar('\n'); }
  }
  printf("t=%d alpha=%ld/%ld D=%.6Lf s=floor(t/D)=%d strings=%ld fails=%ld%s\n", t, an, ad, D, s, n, fails, nearly?" (D*s==t up to 1e-9)":"");
  return fails?2:0;
}

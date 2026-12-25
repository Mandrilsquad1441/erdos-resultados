// g3a.c -- exact g_3(n) for 1 <= n <= N (Erdos Problem #400, OEIS A400981).
// g_3(n) = max{a+b+c-n : a,b,c >= 1, a! b! c! | n!}.
//
// Method (program A):
//  * Lemma: put S = n+t, Q = (n+1)(n+2)...(n+t), M = S!/(a!b!c!) (multinomial).
//    Since M = n! Q / (a!b!c!), we have a!b!c! | n!  <=>  Q | M.
//    By Kummer/Legendre, v_p(M) = (s_p(a)+s_p(b)+s_p(c)-s_p(S))/(p-1)
//    (= number of carries when adding a+b+c in base p). So only the primes
//    p | Q matter: need s_p(a)+s_p(b)+s_p(c) >= s_p(S) + (p-1) v_p(Q).
//  * Feasibility is monotone in t, and g_3(n) >= g_3(n-1)-1 (a witness for
//    n-1 is a witness for n). So for each n we test t = lb+1, lb+2, ... until
//    the first infeasible t.
//  * Test(n,t): exhaustive MSB-first binary digit DP over triples a>=b>=c with
//    a+b+c = S, pruned by the 2-adic carry count and by an upper bound for
//    the base-3 digit sums on dyadic intervals; every surviving leaf is
//    checked against every prime p | Q.
// Output: one line per n: "n g a b c" (a witness with a+b+c = n+g).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

static int NMAX;
static int *spf;          // smallest prime factor
static uint8_t *s3;       // base-3 digit sums
static uint8_t *M3[40];   // M3[i][k] = max s3 on [k*2^i, (k+1)*2^i)
static int M3len[40];

// current test
static uint32_t S; static int L; static int sbit[40];
static int need2;               // required 2-adic carries
static int need3s;              // required s3(a)+s3(b)+s3(c) (0 if 3 does not divide Q)
static int np; static int pr[256], needp[256]; // primes p>=5 dividing Q and required digit sums
static uint32_t wa, wb, wc;     // witness
static long long leaves, nodes;
static int F2[40][3]; // max carries into bits 1..i-1 given carry into bit i
#define NEG (-1000)
static uint8_t *M5[40];
static int need5s;

static int dsum(uint32_t x, int p){ int s=0; while(x){ s+=x%p; x/=p; } return s; }

static int leafcheck(uint32_t a, uint32_t b, uint32_t c){
  leaves++;
  if(c < 1) return 0;
  if(need3s && (int)s3[a]+s3[b]+s3[c] < need3s) return 0;
  for(int k=0;k<np;k++){
    int p=pr[k];
    if(dsum(a,p)+dsum(b,p)+dsum(c,p) < needp[k]) return 0;
  }
  wa=a; wb=b; wc=c; return 1;
}

// process bit i (MSB first). co = carry out of bit i (into bit i+1).
// acc = sum of carries into bits > i already fixed.
static int rec(int i, int co, int acc, int abeq, int bceq, uint32_t A, uint32_t B, uint32_t C){
  nodes++;
  int si = sbit[i];
  for(int m=7;m>=0;m--){
    int x=(m>>2)&1, y=(m>>1)&1, z=m&1;
    if(abeq && x<y) continue;
    if(bceq && y<z) continue;
    int ci = si + 2*co - (x+y+z);
    if(ci<0 || ci>2) continue;
    if(i==0 && ci!=0) continue;
    int acc2 = acc + ci;
    if(i>0){ if(F2[i][ci] < 0 || acc2 + F2[i][ci] < need2) continue; }
    uint32_t A2=A|((uint32_t)x<<i), B2=B|((uint32_t)y<<i), C2=C|((uint32_t)z<<i);
    if(i==0){
      if(acc2 < need2) continue;
      if(leafcheck(A2,B2,C2)) return 1;
      continue;
    }
    if(need3s){
      int u = M3[i][A2>>i] + M3[i][B2>>i] + M3[i][C2>>i];
      if(u < need3s) continue;
    }
    if(need5s){
      int u = M5[i][A2>>i] + M5[i][B2>>i] + M5[i][C2>>i];
      if(u < need5s) continue;
    }
    if(rec(i-1, ci, acc2, abeq && x==y, bceq && y==z, A2, B2, C2)) return 1;
  }
  return 0;
}

static int vp(uint32_t x, int p){ int e=0; while(x%p==0){ x/=p; e++; } return e; }

// is g_3(n) >= t ?
static int test(int n, int t){
  S = (uint32_t)n + t;
  // valuations of Q = (n+1)...(n+t)
  int e2=0, e3=0; np=0;
  static int tp[512], te[512]; int nt=0;
  for(int i=1;i<=t;i++){
    uint32_t x=n+i;
    while(x>1){
      int p=0; for(uint32_t d=2; d*d<=x; d++) if(x%d==0){ p=d; break; } if(!p) p=x;
      int e=0; while(x%p==0){ x/=p; e++; }
      if(p==2) e2+=e; else if(p==3) e3+=e;
      else { int k; for(k=0;k<nt;k++) if(tp[k]==p) break; if(k==nt){ tp[nt]=p; te[nt]=0; nt++; } te[k]+=e; }
    }
  }
  // sort primes ascending (small primes are most restrictive)
  for(int i=1;i<nt;i++){ int p=tp[i], e=te[i], j=i-1; while(j>=0 && tp[j]>p){ tp[j+1]=tp[j]; te[j+1]=te[j]; j--; } tp[j+1]=p; te[j+1]=e; }
  for(int k=0;k<nt;k++){ pr[k]=tp[k]; needp[k]=dsum(S,tp[k]) + (tp[k]-1)*te[k]; }
  np=nt;
  need2 = e2;
  need3s = e3 ? (dsum(S,3) + 2*e3) : 0;
  L=0; while((1u<<L) <= S) L++;
  for(int i=0;i<L;i++) sbit[i]=(S>>i)&1;
  for(int c=0;c<3;c++) F2[1][c] = (sbit[0]+2*c<=3) ? 0 : NEG;
  for(int j=1;j<L;j++) for(int c=0;c<3;c++){ int best=NEG; for(int cp=0;cp<3;cp++){ int w=sbit[j]+2*c-cp; if(w<0||w>3) continue; if(F2[j][cp]<0) continue; if(cp+F2[j][cp]>best) best=cp+F2[j][cp]; } F2[j+1][c]=best; }
  need5s = 0;
  for(int k=0;k<np;k++) if(pr[k]==5) need5s = needp[k];
  return rec(L-1, 0, 0, 1, 1, 0, 0, 0);
}

int main(int argc, char **argv){
  if(argc<2){ fprintf(stderr,"usage: g3single n1 [n2 ...]\n"); return 1; }
  long maxn=0; for(int k=1;k<argc;k++){ long v=atol(argv[k]); if(v>maxn) maxn=v; }
  NMAX = (int)(maxn + 512);
  s3 = malloc(NMAX+1); s3[0]=0; for(int i=1;i<=NMAX;i++) s3[i]=s3[i/3]+i%3;
  int top=0; while((1<<top) <= NMAX) top++;
  M3len[0]=(1<<top); M3[0]=calloc(M3len[0],1);
  for(int k=0;k<M3len[0];k++) M3[0][k]= k<=NMAX ? s3[k] : 0;
  for(int i=1;i<=top;i++){ M3len[i]=M3len[i-1]/2; if(M3len[i]<1) M3len[i]=1; M3[i]=calloc(M3len[i]+1,1);
    for(int k=0;k<M3len[i];k++){ int u=M3[i-1][2*k], v=(2*k+1<M3len[i-1])?M3[i-1][2*k+1]:0; M3[i][k]= u>v?u:v; } }
  { uint8_t *s5=malloc(NMAX+1); s5[0]=0; for(int i=1;i<=NMAX;i++) s5[i]=s5[i/5]+i%5;
    M5[0]=calloc(M3len[0],1); for(int k=0;k<M3len[0];k++) M5[0][k]= k<=NMAX ? s5[k] : 0;
    for(int i=1;i<=top;i++){ M5[i]=calloc(M3len[i]+1,1); for(int k=0;k<M3len[i];k++){ int u=M5[i-1][2*k], v=(2*k+1<M3len[i-1])?M5[i-1][2*k+1]:0; M5[i][k]= u>v?u:v; } }
    free(s5); }
  for(int k=1;k<argc;k++){
    int n=atoi(argv[k]); clock_t t0=clock();
    int g=2; uint32_t a=n,b=1,c=1;
    while(test(n,g+1)){ g++; a=wa; b=wb; c=wc; }
    printf("%d %d %u %u %u  (%.1fs, leaves=%lld)\n",n,g,a,b,c,(double)(clock()-t0)/CLOCKS_PER_SEC,leaves); fflush(stdout);
  }
  return 0;
}

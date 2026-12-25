// w423.c -- independent window checker for the holes of Hofstadter's consecutive-sum sequence.
// usage: w423 HOLESFILE KNOWN LO HI    (HOLESFILE lists every hole < KNOWN; needs (HI+16)/2 <= KNOWN)
// Prints every integer of [LO,HI) that is not a sum of >= 2 consecutive terms.
// Different method from h423.c: works with term indices.  a(n) = n + c(n), c(n) = #{j : h_j - j < n};
// P(n) = a(1)+...+a(n) = T(a(n)) - (sum of the holes below a(n)).  For every block length m the sums
// S_m(i) = P(i+m-1) - P(i-1) increase with i; the first i with S_m(i) >= LO is found by bisection and
// then the block is slid one term at a time (S += next term after the block - first term of the block),
// marking each sum in a bit table of the window.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef long long ll; typedef __int128 i128;
static ll *h, *g; static i128 *HS; static long nh;
static long cnt(ll n){ // #{j : g[j] < n}
  long lo=0, hi=nh; while (lo<hi){ long mid=(lo+hi+1)/2; if (g[mid]<n) lo=mid; else hi=mid-1; } return lo; }
static i128 P(ll n){ if (n<=0) return 0; long c=cnt(n); i128 a=(i128)n+c; return a*(a+1)/2 - HS[c]; }
int main(int argc,char**argv){
  if (argc<5) return 2;
  ll known=atoll(argv[2]), lo=atoll(argv[3]), hi=atoll(argv[4]);
  if ((hi+16)/2>known || lo>=hi || lo<8) { fprintf(stderr,"bad parameters\n"); return 2; }
  FILE*f=fopen(argv[1],"r"); if(!f) return 2;
  long cap=1<<20; h=malloc(8*cap); nh=0; ll x;
  while (fscanf(f,"%lld",&x)==1){ if (x>=known) break; if (nh+3>=cap){cap*=2; h=realloc(h,8*cap);} h[++nh]=x; }
  fclose(f);
  { long c=0; for (long j=nh; j>=1 && h[j]>=known-8; j--) c++;
    if (c>=8){ fprintf(stderr,"no term in [KNOWN-8,KNOWN)\n"); return 2; } }
  h[0]=-1; h[nh+1]=(ll)1<<62;
  g=malloc(8*(nh+2)); HS=malloc(sizeof(i128)*(nh+2)); HS[0]=0; g[0]=-1;
  for (long j=1;j<=nh;j++){ g[j]=h[j]-j; HS[j]=HS[j-1]+h[j]; }
  ll size=hi-lo; unsigned char *bit=calloc(size/8+1,1);
  unsigned long long events=0; ll mlast=0;
  for (ll m=2;;m++){
    if (P(m) >= hi) break;          // even the first m terms are too large
    mlast=m;
    // smallest i >= 1 with S_m(i) >= lo
    ll a=1, b=lo/m+2;               // S_m(b) >= m*b > lo
    while (a<b){ ll mid=a+(b-a)/2; i128 s=P(mid+m-1)-P(mid-1); if (s>=lo) b=mid; else a=mid+1; }
    ll i=a; ll S=(ll)(P(i+m-1)-P(i-1));
    // explicit first and last term of the block, with the index of the next hole after each
    ll xf=i+cnt(i), xl=(i+m-1)+cnt(i+m-1);
    long jf=cnt(i)+1, jl=cnt(i+m-1)+1;      // h[jf] is the first hole > xf, h[jl] the first hole > xl
    while (S<hi){
      ll o=S-lo; bit[o>>3] |= (unsigned char)(1<<(o&7)); events++;
      ll nl=xl+1; while (nl==h[jl]){ nl++; jl++; }   // next term after the block
      ll nf=xf+1; while (nf==h[jf]){ nf++; jf++; }   // second term of the block
      S += nl - xf; xl=nl; xf=nf;
    }
  }
  long nout=0;
  for (ll o=0;o<size;o++) if (!((bit[o>>3]>>(o&7))&1)) { printf("%lld\n",lo+o); nout++; }
  fprintf(stderr,"window [%lld,%lld): %ld holes, %llu block sums, lengths 2..%lld\n",lo,hi,nout,events,mlast);
  return 0;
}

/* Coordinator's own check of #1186 (A(n;4) = min number of monochromatic 4-APs over 2-colourings of {1..n}),
   written without reading the lane's minmono_*.c.
   For n = 35..NMAX in order: exclusion search "is there a colouring of [n] with <= t mono 4-APs?" with t = claimed(n)-1
   when claimed(n) > A(n-1) (otherwise monotonicity A(n) >= A(n-1) gives the lower bound), plus a recount of the witness.
   Search: left to right, colour of position 1 fixed (complement symmetry); count = mono APs with all terms <= i;
   prune when count + Lproved[n-i] > t, where Lproved[m] is the lower bound for A(m) proved earlier in this same run
   (APs inside the suffix (i,n] are disjoint from the counted ones and there are at least A(n-i) of them, by translation). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int n,t; static int col[80]; static int L[80]; static long long nodes; static int thr[2][160];
/* thr[c][x]: number of 4-APs whose first three terms are already coloured c and whose fourth term is x (x not yet coloured).
   Whatever colour x gets, at least min(thr[0][x],thr[1][x]) of them become monochromatic; these APs (3 terms in the prefix)
   are distinct for different x and distinct from the APs lying inside the suffix, so the bound adds up. */
static int newaps(int i){ int c=col[i],k=0; for(int d=1;i-3*d>=1;d++) if(col[i-d]==c&&col[i-2*d]==c&&col[i-3*d]==c) k++; return k; }
static int dfs(int i,int cnt){ nodes++;
  if(i>n) return 1;
  for(int c=0;c<2;c++){ if(i==1&&c==1) break; col[i]=c;
    int k=cnt+thr[c][i];
    if(k+L[n-i]>t) continue;
    /* new threats created by i as third term: (i-2d, i-d, i) coloured c -> fourth term i+d */
    int ds[40],nd=0;
    for(int d=1;i-2*d>=1;d++) if(col[i-d]==c&&col[i-2*d]==c){ if(i+d<=n){ thr[c][i+d]++; ds[nd++]=d; } }
    int extra=0; for(int x=i+1;x<=n;x++){ int a=thr[0][x],b=thr[1][x]; extra+= a<b?a:b; }
    int ok = (k+L[n-i]+extra<=t) && dfs(i+1,k);
    for(int j=0;j<nd;j++) thr[c][i+ds[j]]--;
    if(ok) return 1; }
  return 0; }
static int countw(const char*w,int len){ int k=0; for(int a=1;a<=len;a++) for(int d=1;a+3*d<=len;d++){ char c=w[a-1]; if(w[a-1+d]==c&&w[a-1+2*d]==c&&w[a-1+3*d]==c) k++; } return k; }
int main(int argc,char**argv){
  /* argv[1]: file with lines "n value witness" for n=35..NMAX */
  int claimed[80]={0}; char wit[80][80]; FILE*f=fopen(argv[1],"r"); int nn,v; char w[100]; int NMAX=0;
  while(fscanf(f,"%d %d %99s",&nn,&v,w)==3){ claimed[nn]=v; strcpy(wit[nn],w); if(nn>NMAX)NMAX=nn; }
  for(int m=0;m<=34;m++) L[m]=0;   /* van der Waerden W(2,4)=35: we do not assume it, we prove A(n)>=1 at n=35 below */
  int prev=0; 
  for(n=35;n<=NMAX;n++){
    int cw = (int)strlen(wit[n])==n ? countw(wit[n],n) : -1;
    long long nd=0; int excluded=1;
    if(claimed[n]>prev){ t=claimed[n]-1; nodes=0; excluded = !dfs(1,0); nd=nodes; }
    int okv = excluded && cw==claimed[n] && claimed[n]>=prev;
    printf("n=%d claimed=%d witness_count=%d exclusion(t=%d)=%s nodes=%lld -> %s\n",n,claimed[n],cw,claimed[n]>prev?claimed[n]-1:-1,
           claimed[n]>prev?(excluded?"none":"FOUND"):"by monotonicity",nd, okv?"OK":"FAIL");
    fflush(stdout);
    if(!okv) return 1;
    L[n]=claimed[n]; prev=claimed[n];
  }
  return 0; }

// Independent check (program 2): all 2^25 two-colourings M of K_{5,5} (bit r*5+c).
// (C) pair condition: for two rows (and two columns), each of the 4 colour patterns occurs at most twice.
// (L1) two different column pairs P,Q whose "equal-colour row sets" share >=2 rows must be disjoint pairs with the same set.
// (L2) inside an equal-colour row set of a column pair, no column has 3 rows of the same colour.  (also transposed)
// Survivors are compared with the target pattern T up to row/column permutations, colour swap and transposition.
#include <stdio.h>
#include <stdlib.h>
static int pc(unsigned x){return __builtin_popcount(x);}
static int perm[120][5],np=0;
static void gen(int*a,int k){ if(k==5){for(int i=0;i<5;i++)perm[np][i]=a[i];np++;return;} for(int i=k;i<5;i++){int t=a[k];a[k]=a[i];a[i]=t;gen(a,k+1);t=a[k];a[k]=a[i];a[i]=t;} }
static int paircond(const unsigned*r){ // r[i] 5-bit rows
  for(int i=0;i<5;i++)for(int j=i+1;j<5;j++){unsigned x=r[i],y=r[j];
    if(pc(x&y)>2||pc(~x&~y&31)>2||pc(x&~y&31)>2||pc(~x&y&31)>2)return 0;} return 1;}
static int lemmas(const unsigned*r){ // r rows; pairs of columns
  unsigned eq[5][5];
  for(int y=0;y<5;y++)for(int z=y+1;z<5;z++){unsigned e=0;for(int x=0;x<5;x++)if(((r[x]>>y)&1)==((r[x]>>z)&1))e|=1u<<x;eq[y][z]=e;}
  for(int y=0;y<5;y++)for(int z=y+1;z<5;z++)for(int y2=0;y2<5;y2++)for(int z2=y2+1;z2<5;z2++){
    if(y==y2&&z==z2)continue;
    if(pc(eq[y][z]&eq[y2][z2])>=2){ if(y==y2||y==z2||z==y2||z==z2)return 1; if(eq[y][z]!=eq[y2][z2])return 1; } }
  for(int y=0;y<5;y++)for(int z=y+1;z<5;z++)for(int w=0;w<5;w++){int c1=0,c0=0;for(int x=0;x<5;x++)if(eq[y][z]>>x&1){if(r[x]>>w&1)c1++;else c0++;} if(c1>2||c0>2)return 2;}
  return 0;}
int main(){ int a[5]={0,1,2,3,4}; gen(a,0);
  const char*T[5]={"00001","00110","01010","10100","11000"}; unsigned t[5]; for(int i=0;i<5;i++){t[i]=0;for(int j=0;j<5;j++)if(T[i][j]=='1')t[i]|=1u<<j;}
  // orbit of T
  static unsigned char orb[1<<25]; long long orbsz=0;
  for(int tr=0;tr<2;tr++)for(int fl=0;fl<2;fl++)for(int p=0;p<120;p++)for(int q=0;q<120;q++){unsigned m=0;for(int i=0;i<5;i++)for(int j=0;j<5;j++){int b=(t[perm[p][i]]>>perm[q][j])&1; if(fl)b^=1; if(b){ if(tr)m|=1u<<(j*5+i); else m|=1u<<(i*5+j);} } if(!orb[m]){orb[m]=1;orbsz++;}}
  long long adm=0,kill1=0,kill2=0,surv=0,survInOrbit=0;
  for(unsigned m=0;m<(1u<<25);m++){ unsigned r[5],c[5]; for(int i=0;i<5;i++)r[i]=(m>>(5*i))&31; for(int j=0;j<5;j++){c[j]=0;for(int i=0;i<5;i++)if(r[i]>>j&1)c[j]|=1u<<i;}
    if(!paircond(r)||!paircond(c))continue; adm++;
    int k=lemmas(r); if(!k)k=lemmas(c);
    if(k==1)kill1++; else if(k==2)kill2++; else {surv++; if(orb[m])survInOrbit++;} }
  printf("admissible=%lld killed_by_L1=%lld killed_by_L2=%lld survivors=%lld survivors_in_orbit_of_T=%lld orbit_size=%lld\n",adm,kill1,kill2,surv,survInOrbit,orbsz);
  return 0;}

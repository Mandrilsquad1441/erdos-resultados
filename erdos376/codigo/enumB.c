// Enumerador B (Erdos #376): "salto de rana". x -> menor elemento >= x de S_7, luego de S_5,
// luego de S_3, hasta punto fijo (entonces x esta en la interseccion), se imprime y x := x+1.
// S_b = enteros cuyos digitos en base b son todos <= (b-1)/2.
// Uso: ./enumB E   -> imprime todos los n en [0,10^E] de S_3 ∩ S_5 ∩ S_7, en orden creciente.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
#define NL 12
#define MAXD 480
typedef struct { u64 w[NL]; } big;
static int cmpb(const big*a,const big*b){ for(int i=NL-1;i>=0;i--){ if(a->w[i]!=b->w[i]) return a->w[i]<b->w[i]?-1:1;} return 0; }
static u64 divsmall(big*a,u64 d){ u128 r=0; for(int i=NL-1;i>=0;i--){ u128 cur=(r<<64)|a->w[i]; a->w[i]=(u64)(cur/d); r=cur%d; } return (u64)r; }
static void mulsmalladd(big*a,u64 m,u64 c){ u128 carry=c; for(int i=0;i<NL;i++){ u128 cur=(u128)a->w[i]*m+carry; a->w[i]=(u64)cur; carry=cur>>64; } if(carry){fprintf(stderr,"overflow\n");exit(2);} }
static int iszero(const big*a){ for(int i=0;i<NL;i++) if(a->w[i]) return 0; return 1; }
static const int BASE[3]={7,5,3}, CH[3]={22,27,40};
static u64 CHP[3];
// digitos de x en base b (menos significativo primero); devuelve cuantos
static int todigits(big x,int bi,unsigned char*d){ int b=BASE[bi],n=0; while(!iszero(&x)){ u64 r=divsmall(&x,CHP[bi]); for(int k=0;k<CH[bi];k++){ d[n++]=r%b; r/=b; } } while(n>0&&d[n-1]==0) n--; return n; }
static void fromdigits(big*x,int bi,const unsigned char*d,int n){ int b=BASE[bi]; memset(x,0,sizeof *x); int top=((n+CH[bi]-1)/CH[bi])*CH[bi]; for(int s=top-CH[bi];s>=0;s-=CH[bi]){ u64 c=0; for(int k=CH[bi]-1;k>=0;k--){ int idx=s+k; c=c*b+(idx<n?d[idx]:0);} mulsmalladd(x,CHP[bi],c);} }
// menor y>=x en S_b; devuelve 1 si cambio
static int nextS(big*x,int bi){ unsigned char d[MAXD+2]; int b=BASE[bi],m=(b-1)/2; int n=todigits(*x,bi,d); int i=n-1; while(i>=0&&d[i]<=m) i--; if(i<0) return 0; int j=i+1; while(j<n&&d[j]>=m) j++; if(j>=n){ d[j]=1; n=j+1; } else d[j]++; if(n>MAXD){fprintf(stderr,"digit overflow\n");exit(2);} for(int k=0;k<j;k++) d[k]=0; fromdigits(x,bi,d,n); return 1; }
static void printdec(big x){ u64 parts[40]; int n=0; const u64 T=10000000000000000000ULL; if(iszero(&x)){puts("0");return;} while(!iszero(&x)) parts[n++]=divsmall(&x,T); printf("%llu",(unsigned long long)parts[n-1]); for(int i=n-2;i>=0;i--) printf("%019llu",(unsigned long long)parts[i]); putchar('\n'); }
int main(int argc,char**argv){ int E=atoi(argv[1]); if(E>200){fprintf(stderr,"E<=200\n");return 2;}
  for(int i=0;i<3;i++){ CHP[i]=1; for(int k=0;k<CH[i];k++) CHP[i]*=BASE[i]; }
  big X; memset(&X,0,sizeof X); X.w[0]=1; for(int i=0;i<E;i++) mulsmalladd(&X,10,0);
  big x; memset(&x,0,sizeof x); unsigned long long steps=0,cnt=0;
  for(;;){ int stable=0,bi=0; // stable = numero de bases consecutivas sin cambio
    while(stable<3){ steps++; if(nextS(&x,bi)){ stable=1; if(cmpb(&x,&X)>0) goto done; } else stable++; bi=(bi+1)%3; }
    if(cmpb(&x,&X)>0) break; printdec(x); cnt++; mulsmalladd(&x,1,1); }
done: fprintf(stderr,"E=%d terminos(incl. 0)=%llu llamadas_next=%llu\n",E,cnt,steps); return 0; }

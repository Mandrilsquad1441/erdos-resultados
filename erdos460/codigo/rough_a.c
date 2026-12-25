/* Programa A (directo): R(n) = suma de 1/a sobre 1<=a<n tales que ningun primo q<=a divide n-a
   (roughSum de Formal Conjectures, Erdos #460 parte iii).
   Lema usado: si a > isqrt(n), entonces n-a es "rugoso" sii n-a = 1 o n-a es primo y n-a > a.
   Para a <= isqrt(n) se usa la definicion: spf(n-a) > a.
   Uso: ./rough_a N salida.bin   (escribe R(n) para n=0..N como double; imprime tabla diadica) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
static long isqrt_l(long n){ long r=(long)sqrt((double)n); while(r*r>n) r--; while((r+1)*(r+1)<=n) r++; return r; }
int main(int argc,char**argv){
  long N=atol(argv[1]); const char*out=argc>2?argv[2]:NULL;
  uint32_t*spf=calloc(N+1,4);
  for(long i=2;i<=N;i++) if(!spf[i]){ for(long j=i;j<=N;j+=i) if(!spf[j]) spf[j]=(uint32_t)i; }
  long np=0; for(long i=2;i<=N;i++) if(spf[i]==i) np++;
  uint32_t*pr=malloc(4*np); np=0; for(long i=2;i<=N;i++) if(spf[i]==i) pr[np++]=(uint32_t)i;
  double*inv=malloc(8*(N+1)); inv[0]=0; for(long m=1;m<=N;m++) inv[m]=1.0/(double)m;
  double*R=calloc(N+1,8);
  long lo=0, hi=0; /* lo: primer indice con 2p>n ; hi: primer indice con p >= n-A0 */
  for(long n=2;n<=N;n++){
    long A0=isqrt_l(n); long lim=A0<n-1?A0:n-1;
    double s1=0;
    for(long a=1;a<=lim;a++){ long m=n-a; if(m==1 || (long)spf[m]>a) s1+=inv[a]; }
    double s2=0;
    if(n-1>A0) s2+=inv[n-1]; /* a=n-1, n-a=1 */
    while(lo<np && 2L*pr[lo]<=n) lo++;
    while(hi<np && (long)pr[hi]<n-A0) hi++;
    for(long i=lo;i<hi;i++) s2+=inv[n-pr[i]];
    R[n]=s1+s2;
  }
  /* tabla diadica */
  for(int k=1;(1L<<k)<=N;k++){
    long b=1L<<k, e=(1L<<(k+1))-1; if(e>N) e=N;
    long am=-1; double mn=1e300, mn2=1e300; double sum=0;
    for(long n=b;n<=e;n++){ double v=R[n]; sum+=v; if(v<mn){ mn2=mn; mn=v; am=n;} else if(v<mn2) mn2=v; }
    printf("bloque [2^%d,%ld] cuenta=%ld min=%.12f en n=%ld segundo=%.12f media=%.12f\n",k,e,e-b+1,mn,am,mn2,sum/(e-b+1));
  }
  if(out){ FILE*f=fopen(out,"wb"); fwrite(R,8,N+1,f); fclose(f); }
  return 0;
}

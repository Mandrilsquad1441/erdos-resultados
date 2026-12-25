/* Comprobacion numerica de la cadena de desigualdades (pasos 2-5) con primos reales.
   Para lambda = log n dado, Y = floor(C*lambda^2), ventana K = (yY, Y], H = ceil(3Y/lambda),
   K' = (yY+H, Y].  c'_p = #{ j>=2 : jp in K' } ;  theta_t = sum_{p<=Y, c'_p>=t} log p.
   B = (1/|K|) * sum_{t>=1} sum_{i=1}^{H} max(0, theta_t - i*lambda'),  lambda' = lambda + log(1+H/n) ~ lambda.
   Si B > 2*lambda, el promedio de log u(n,k) sobre K supera 2 log n, luego f(n) <= Y
   (para todo n con log n <= lambda y n >= Y).  Uso: ./cota_explicita lambda C y_num y_den   */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
int main(int argc,char**argv){
  double lam=atof(argv[1]), C=atof(argv[2]); long yn=atol(argv[3]), yd=atol(argv[4]);
  long Y=(long)floor(C*lam*lam);
  long H=(long)ceil(3.0*Y/lam);
  long yY=(Y*yn)/yd;               /* floor(yY) ; K = {yY < k <= Y} */
  long N=Y-yY;
  long lo=yY+H;                    /* K' = {lo < k <= Y} */
  char *comp=calloc(Y+1,1);
  for(long i=2;i*i<=Y;i++) if(!comp[i]) for(long j=i*i;j<=Y;j+=i) comp[j]=1;
  long maxc=Y; double *hist=calloc(Y/2+3,sizeof(double));
  for(long p=2;p<=Y;p++) if(!comp[p]){
    long a=Y/p, b=lo/p; if(b<1) b=1;   /* j in (lo/p, Y/p], j>=2 */
    long c=a-b; if(c<0) c=0;
    if(c>0) hist[c]+=log((double)p);
  }
  /* theta_t = sum_{c>=t} hist[c] */
  long cmax=0; for(long c=Y/2+2;c>0;c--) if(hist[c]>0){cmax=c;break;}
  double lamp=lam; /* lambda' = log(n+H) = lam + log(1+H/n), H/n despreciable (<1e-80) */
  long double B=0, th=0;
  for(long t=cmax;t>=1;t--){
    th+=hist[t];
    long double x=th/lamp; long m=(long)floorl(x); if(m>H) m=H;
    B+= (long double)m*th - (long double)lamp*m*(m+1)/2.0L;
  }
  B/=N;
  printf("lambda=%.1f C=%.3f y=%ld/%ld Y=%ld H=%ld |K|=%ld  B=%.4Lf  2*lambda=%.4f  B/(2lambda)=%.5Lf %s\n",
         lam,C,yn,yd,Y,H,N,B,2*lam,B/(2*lam), (B>2*lam)?"CERTIFICA f(n)<=Y":"no basta");
  return 0;
}

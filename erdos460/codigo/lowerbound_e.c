/* Programa E: cota inferior rigurosa del totalSum de Erdos #460 para todo n<=N, en las dos convenciones.
   S(n) = R(n) + P(n), con R = roughSum (leido de R.bin, calculado por los programas A y B) y
   P = suma de 1/d sobre los d seleccionados "propios" (algun primo <= d divide n-d).
   P(n) >= P_T(n) := la misma suma restringida a d <= T, que depende solo del prefijo del greedy hasta T.
   Escribe LB_B(n) = R(n)+P_T^B(n) y LB_A(n) = R(n)+P_T^A(n) como double.
   Uso: ./lowerbound_e N T R.bin LB_B.bin LB_A.bin */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){
  long N=atol(argv[1]); long T=atol(argv[2]);
  double*R=malloc(8*(N+1)); FILE*f=fopen(argv[3],"rb"); if(fread(R,8,N+1,f)!=(size_t)(N+1)){fprintf(stderr,"R corto\n");return 1;} fclose(f);
  uint32_t*spf=calloc(N+1,4); for(long i=2;i<=N;i++) if(!spf[i]) for(long j=i;j<=N;j+=i) if(!spf[j]) spf[j]=(uint32_t)i;
  uint32_t*stamp=calloc(N+1,4); uint32_t id=0;
  double*LB[2]; LB[0]=calloc(N+1,8); LB[1]=calloc(N+1,8);
  for(long n=2;n<=N;n++){
    for(int iz=0;iz<2;iz++){
      id++;
      if(iz){ long x=n; while(x>1){ long p=spf[x]; stamp[p]=id; while(x%p==0) x/=p; } }
      double PT=0; long lim=T<n-1?T:n-1;
      for(long d=1;d<=lim;d++){
        long m=n-d; int ok=1;
        if(d>1){ long x=m; while(x>1){ long p=spf[x]; if(stamp[p]==id){ok=0;break;} while(x%p==0) x/=p; } }
        if(!ok) continue;
        { long x=m; while(x>1){ long p=spf[x]; stamp[p]=id; while(x%p==0) x/=p; } }
        if(m>=2 && (long)spf[m]<=d) PT+=1.0/(double)d;
      }
      LB[iz][n]=R[n]+PT;
    }
  }
  f=fopen(argv[4],"wb"); fwrite(LB[1],8,N+1,f); fclose(f);
  f=fopen(argv[5],"wb"); fwrite(LB[0],8,N+1,f); fclose(f);
  return 0;
}

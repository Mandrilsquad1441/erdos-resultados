/* Programa B (Erdos #1059), escrito aparte del programa A y con otro esquema:
   un byte por impar; para cada k se recorren los PRIMOS q de la ventana
   [L-k!, L+S-k!) y se marca como "malo" p = q + k!  (en vez de consultar,
   para cada primo p, si p-k! es primo).  Ventana ampliada para k <= 10.
   Cuenta primos p en [A,B) con p-k! compuesto para todo k con k! < p.
   Uso: conteo_b A B   (A, B multiplos de 2) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned long long ull;
#define S (1ULL<<23)

static unsigned *base; static long nbase;

/* comp[i] != 0  <=>  x = lo + 2*i + 1 no es primo  (lo par) */
static void cribar_impares(ull lo, ull n, unsigned char *comp){
  ull m = n/2;
  memset(comp, 0, m);
  for(long t=0; t<nbase; t++){
    ull q = base[t], q2 = q*q;
    if(q2 >= lo + n) break;
    ull x;
    if(q2 >= lo) x = q2;
    else { x = ((lo + q - 1)/q)*q; if(!(x&1)) x += q; }
    for(ull i=(x-lo-1)>>1; i<m; i+=q) comp[i]=1;
  }
  if(lo==0) comp[0]=1;   /* 1 */
}

int main(int argc, char **argv){
  if(argc<3) return 1;
  ull A = strtoull(argv[1],0,10), B = strtoull(argv[2],0,10);
  ull f[21]; f[0]=1; int K=0;
  for(int k=1;k<=20;k++){ f[k]=f[k-1]*k; if(f[k]<B) K=k; else break; }
  /* primos base (impares) hasta sqrt(B) con criba simple */
  ull r=1; while(r*r<=B) r++;
  unsigned char *c = calloc(r+1,1); base = malloc(sizeof(unsigned)*(r+1)); nbase=0;
  for(ull i=3;i<=r;i+=2){ if(c[i]) continue; base[nbase++]=(unsigned)i; for(ull j=i*i;j<=r;j+=2*i) c[j]=1; }
  free(c);
  const int KE = 10; ull E = f[KE];       /* ventana ampliada: k <= 10 */
  unsigned char *we = malloc((S+E)/2+8), *wk = malloc(S/2+8), *bad = malloc(S/2+8), *sbad = malloc(S/2+8);
  ull *lp = malloc(sizeof(ull)*((S+E)/4+16)); /* primos de la ventana ampliada, en orden */
  /* puntos de control: 10^e, 2*10^e, 5*10^e en (A,B] */
  ull cp[100]; int ncp=0;
  for(ull t=10; t<=B; t*=10){ ull v[3]={t,2*t,5*t}; for(int i=0;i<3;i++) if(v[i]>A && v[i]<=B) cp[ncp++]=v[i]; if(t > B/10) break; }
  for(int i=0;i<ncp;i++) for(int j=i+1;j<ncp;j++) if(cp[j]<cp[i]){ull x=cp[i];cp[i]=cp[j];cp[j]=x;}
  ull nO=0, nS=0, np=0, s1=0, s2=0; int ic=0;
  for(ull L=A; L<B; L+=S){
    ull n = (B-L < S)? B-L : S;
    ull loE = (L>=E)? L-E : 0;
    cribar_impares(loE, L+n-loE, we);
    memset(bad,0,n/2); memset(sbad,0,n/2);
    if(L==0){ np++; nO++; }                 /* p = 2: 2-1! = 1, no primo pero no compuesto */
    long nlp=0;                             /* lista de primos impares de la ventana ampliada */
    for(ull i=0;i<(L+n-loE)/2;i++) if(!we[i]) lp[nlp++] = loE+2*i+1;
    /* k = 2..min(K,10): primos q de [L-k!, L+n-k!) dentro de la ventana ampliada */
    for(int k=2;k<=K;k++){
      ull fk=f[k];
      if(fk >= L+n) break;
      ull lo = (L>fk)? L-fk : 0, hi = L+n-fk;   /* q en [lo,hi) */
      unsigned char *w; ull wlo;
      if(k<=KE){ w=we; wlo=loE; }
      else { cribar_impares(lo, hi-lo, wk); w=wk; wlo=lo; }
      if(k<=KE){
        /* busqueda binaria del primer primo >= lo en la lista */
        long a=0, b=nlp; while(a<b){ long mid=(a+b)/2; if(lp[mid]<lo) a=mid+1; else b=mid; }
        for(long t=a; t<nlp && lp[t]<hi; t++) bad[(lp[t]+fk-L)>>1] = 1;
      } else {
        ull qs = lo|1ULL;                    /* primer impar >= lo */
        for(ull q=qs; q<hi; q+=2){
          if(w[(q-wlo-1)>>1]) continue;      /* q no primo */
          bad[(q+fk-L)>>1] = 1;              /* p = q + k! */
        }
      }
      /* p - k! = 1: no compuesto (solo convencion estricta) */
      if(fk+1 >= L && fk+1 < L+n) sbad[(fk+1-L)>>1] = 1;
    }
    for(ull i=0;i<n/2;i++){
      ull p = L + 2*i + 1;
      while(ic<ncp && p>cp[ic]){ printf("CP %llu estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",cp[ic],nS,nO,np,s1,s2); ic++; }
      if(we[(p-loE-1)>>1]) continue;
      np++;
      if(p==3) continue;                    /* 3-1 = 2 primo */
      if(bad[i]) continue;
      nO++;
      if(sbad[i]) continue;                 /* p = k!+1: p-k! = 1 no es compuesto */
      nS++; s1+=p; s2+=p*p;
    }
  }
  while(ic<ncp){ printf("CP %llu estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",cp[ic],nS,nO,np,s1,s2); ic++; }
  printf("FIN [%llu,%llu) estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",A,B,nS,nO,np,s1,s2);
  return 0;
}

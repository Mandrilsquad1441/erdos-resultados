/* Programa A (Erdos #1059): cuenta los primos p en [A,B) tales que p - k! es
   compuesto para todo k con k! < p.  Criba segmentada de impares en bits.
   Dos convenciones: "estricta" (1 no es compuesto) y "OEIS" (basta no primo).
   Uso: conteo_a A B   (A,B pares, B <= 2e12).  Imprime, para cada punto de
   control c en (A,B], los recuentos acumulados de los primos en [A,c] y
   sumas de control (suma de p y de p^2 mod 2^64) de la lista estricta. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef uint64_t u64;
static u64 fact[20];
static int nf;               /* factoriales 1!..nf! relevantes (k>=2 aqui) */
static uint32_t *bp; static int nbp;   /* primos impares hasta sqrt(B) */

#define SEG (1ULL<<24)        /* numeros por segmento */

/* bits[i] = 1 si lo+2i+1 es compuesto (o 1); lo par */
static void criba(u64 lo, u64 len, uint8_t *bits){
  u64 nodd = len/2;
  memset(bits, 0, (nodd+7)/8);
  for(int j=0;j<nbp;j++){
    u64 q = bp[j];
    if(q*q >= lo+len) break;
    u64 start = q*q;
    if(start < lo+1){
      u64 r = (lo+1) % q;            /* primer multiplo de q >= lo+1 */
      start = (r==0)? lo+1 : lo+1 + (q-r);
      if((start & 1ULL)==0) start += q; /* impar */
    }
    for(u64 i=(start-lo-1)/2; i<nodd; i+=q) bits[i>>3] |= (uint8_t)(1u<<(i&7));
  }
  if(lo==0) bits[0] |= 1; /* el 1 no es primo */
}
static inline int esprimo(const uint8_t *bits, u64 lo, u64 v){ /* v impar en ventana */
  u64 i=(v-lo-1)/2; return !((bits[i>>3]>>(i&7))&1);
}

int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"uso: %s A B\n",argv[0]);return 1;}
  u64 A=strtoull(argv[1],0,10), B=strtoull(argv[2],0,10);
  if((A&1)||(B&1)||B<=A){fprintf(stderr,"A,B pares, A<B\n");return 1;}
  /* factoriales */
  u64 f=1; nf=0; for(int k=1;k<20;k++){ f*=k; fact[k]=f; if(f>=B){ break;} nf=k; }
  /* primos base hasta sqrt(B) */
  u64 r=(u64)sqrt((double)B)+2; while(r*r<B) r++;
  uint8_t *s=calloc(r+1,1); bp=malloc(sizeof(uint32_t)*(r/2+10)); nbp=0;
  for(u64 i=2;i<=r;i++) if(!s[i]){ if(i>2) bp[nbp++]=(uint32_t)i; for(u64 j=i*i;j<=r;j+=i) s[j]=1; }
  free(s);
  /* puntos de control */
  u64 cps[64]; int ncp=0;
  for(u64 p10=10; p10<=B && ncp<60; p10*=10){
    u64 m[3]={1,2,5};
    for(int t=0;t<3;t++){ u64 c = p10*m[t]; if(c>A && c<=B) cps[ncp++]=c; }
  }
  /* ordenar */
  for(int i=0;i<ncp;i++) for(int j=i+1;j<ncp;j++) if(cps[j]<cps[i]){u64 t=cps[i];cps[i]=cps[j];cps[j]=t;}
  u64 D0 = 362880; /* 9! : ventana principal cubre p - k! para k<=9 */
  int KMAIN = 9;
  uint8_t *wm = malloc((SEG+D0)/16+16);
  uint8_t *wk[20]; for(int k=10;k<=nf;k++) wk[k]=malloc(SEG/16+16);
  u64 cnt_s=0, cnt_o=0, sum_s=0, sq_s=0, nprimes=0; int ci=0;
  for(u64 L=A; L<B; L+=SEG){
    u64 len = (B-L<SEG)? B-L : SEG;
    u64 lom = (L>D0)? L-D0 : 0;
    criba(lom, L+len-lom, wm);
    u64 lok[20];
    for(int k=KMAIN+1;k<=nf;k++){
      if(fact[k] < L+len){
        lok[k] = (L>fact[k])? L-fact[k] : 0;
        u64 hi = L+len-fact[k];
        criba(lok[k], hi-lok[k], wk[k]);
      }
    }
    /* p = 2 */
    if(L==0 && 2<B){ /* 2-1!=1: OEIS si, estricta no */ cnt_o++; nprimes++; }
    for(u64 p=L+1; p<L+len; p+=2){
      while(ci<ncp && p>cps[ci]){ printf("CP %llu estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",(unsigned long long)cps[ci],(unsigned long long)cnt_s,(unsigned long long)cnt_o,(unsigned long long)nprimes,(unsigned long long)sum_s,(unsigned long long)sq_s); fflush(stdout); ci++; }
      if(p<3) continue;
      if(!esprimo(wm,lom,p)) continue;
      nprimes++;
      int malo_o=0, malo_s=0;
      /* k=1 (y k=0): p-1 par; primo solo si p=3 */
      if(p==3){ malo_o=malo_s=1; }
      for(int k=2;k<=nf && !malo_o;k++){
        if(fact[k] >= p) break;
        u64 d=p-fact[k];
        if(d==1){ malo_s=1; continue; }
        int pr = (k<=KMAIN)? esprimo(wm,lom,d) : esprimo(wk[k],lok[k],d);
        if(pr){ malo_o=1; malo_s=1; }
      }
      if(!malo_o) cnt_o++;
      if(!malo_s){ cnt_s++; sum_s+=p; sq_s+=p*p; }
    }
  }
  while(ci<ncp){ printf("CP %llu estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",(unsigned long long)cps[ci],(unsigned long long)cnt_s,(unsigned long long)cnt_o,(unsigned long long)nprimes,(unsigned long long)sum_s,(unsigned long long)sq_s); ci++; }
  printf("FIN [%llu,%llu) estricta %llu oeis %llu primos %llu sumaP %llu sumaP2 %llu\n",(unsigned long long)A,(unsigned long long)B,(unsigned long long)cnt_s,(unsigned long long)cnt_o,(unsigned long long)nprimes,(unsigned long long)sum_s,(unsigned long long)sq_s);
  return 0;
}

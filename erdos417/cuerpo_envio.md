# Erdős #417: $V'(x)$ exacto hasta $10^{10}$ y extremos exactos de $V(x)/V'(x)$ en cada década hasta $10^{10}$

**Tipo:** resultado parcial y computacional. **No** decide si existe $\lim V(x)/V'(x)$. Amplía de $10^7$ a $10^{10}$ la tabla del informe de este sitio (28-07-2026).

## 1. Enunciado y notación

$V'(x)=\#\{\phi(m):1\le m\le x\}$ y $V(x)=\#\{\phi(m)\le x: m\ge 1\}$. Erdős pregunta si existe $\lim V(x)/V'(x)$. Escribo $E(x)=V(x)-V'(x)$ y $\ell(v)=\min\{n:\phi(n)=v\}$ (la menor preimagen del totiente $v$).

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/417, 28-07-2026): $V$ y $V'$ exactos hasta $10^7$; el lema de captura (lema 2 abajo); $\limsup V/V'>1$ módulo Ford; y los extremos exactos de $V/V'$ sobre los enteros de $[10^6,10^7]$: $191304/174077$ en $x=1\,065\,149$ y $160981/146316$ en $x=1\,836\,360$.
- **$V$** ya estaba calculado más lejos: OEIS A221283 ($V(10^k)$ hasta $10^{13}$), la tabla de Ford (1998) hasta $5\cdot10^8$ y Zeraoulia (2026, en la biblioteca de plasma-ai/erdos) hasta $10^{10}$. Aquí recalculo $V$ solo como control.
- **$V'(n)$** es OEIS A061070, que el issue #41 de teorth/erdosproblems enlaza con #417. Su b-file llega a $n=10^4$.
- **El paquete de verificación del sitio para #416** (21-10-2026, repositorio `pw/erdosproblemaday-verification`, fichero `416/openai-referee/numerics/analyze.out`) da los recuentos $N_0(x)$ de menores preimágenes para $x=10^6,10^7,10^8$. Por el lema 1, $N_0(x)=V'(x)$. Así que **$V'(10^8)=13\,663\,779$ ya era público**, aunque no con ese nombre.
- **No encontré** $V'(x)$ para ningún $x>10^8$, ni extremos de $V/V'$ fuera de $[10^6,10^7]$. Busqué en GitHub (repositorios y código: «erdos 417», A061070 y los valores nuevos junto a «totient» y «phi»), en los issues de teorth/erdosproblems, en la wiki y la biblioteca de plasma-ai/erdos (#417 figura abierto y sin reclamaciones; la entrada de Zeraoulia solo trata $V$), en arXiv, en OEIS (la sucesión $V'(10^k)=4,34,264,2160,\dots$ no está), en MathMining (0 envíos sobre #417) y en los envíos de este sitio.

## 3. Resultados

### Resultado 1 (d): tabla exacta

Con * marco los valores de $V'$ que no encontré publicados. Todos los valores de $V$ coinciden con los publicados.

| $x$ | $V(x)$ | $V'(x)$ | $E(x)$ | $V/V'$ |
|---|---|---|---|---|
| $10^7$ | 1 634 372 | 1 485 793 | 148 579 | 1,100000 |
| $2\cdot10^7$ | 3 183 543 | 2 893 424 * | 290 119 | 1,100268 |
| $5\cdot10^7$ | 7 699 989 | 6 996 848 * | 703 141 | 1,100494 |
| $10^8$ | 15 037 909 | 13 663 779 | 1 374 130 | 1,100567 |
| $2\cdot10^8$ | 29 395 153 | 26 705 458 * | 2 689 695 | 1,100717 |
| $5\cdot10^8$ | 71 399 658 | 64 854 191 * | 6 545 467 | 1,100926 |
| $10^9$ | 139 847 905 | 127 008 756 * | 12 839 149 | 1,101089 |
| $2\cdot10^9$ | 274 107 751 | 248 923 624 * | 25 184 127 | 1,101172 |
| $5\cdot10^9$ | 667 935 656 | 606 480 512 * | 61 455 144 | 1,101331 |
| $10^{10}$ | 1 311 179 363 | 1 190 430 236 * | 120 749 127 | 1,101433 |

### Resultado 2 (d): extremos exactos de $V(x)/V'(x)$ sobre todos los enteros de cada década

| intervalo | mínimo | en $x=$ | máximo | en $x=$ |
|---|---|---|---|---|
| $[10^6,10^7]$ (ya publicado) | $191304/174077\approx1{,}098962$ | 1 065 149 | $160981/146316\approx1{,}100228$ | 1 836 360 |
| $[10^7,10^8]$ * | $110723/100662\approx1{,}099948$ | 10 168 541 | $13017689/11827289\approx1{,}100649$ | 86 133 490 |
| $[10^8,10^9]$ * | $15045753/13670957\approx1{,}100563$ | 100 054 243 | $134516297/122165621\approx1{,}101098$ | 960 724 576 |
| $[10^9,10^{10}]$ * | $143916074/130704813\approx1{,}101077$ | 1 029 994 379 | $72840596/66132547\approx1{,}101433$ | 9 999 618 160 |

Las fracciones están reducidas, y $x$ es el menor entero del intervalo donde se alcanza el extremo. Consecuencia: para todo entero $x\in[10^8,10^{10}]$ se cumple $1{,}100563\ldots\le V(x)/V'(x)\le1{,}101433\ldots$; y los mínimos por década crecen estrictamente desde $[10^6,10^7]$.

## 4. Dos lemas elementales (a)

**Lema 1.** $V'(x)=\#\{v\le x:\ v \text{ es totiente y } \ell(v)\le x\}$, y por tanto $E(x)=\#\{v\le x:\ \ell(v)>x\}$.
*Prueba.* Si $\phi(m)=v$ con $m\le x$, entonces $v\le m\le x$ y $\ell(v)\le m\le x$. Recíprocamente, si $\ell(v)\le x$, $v=\phi(\ell(v))$ cuenta en $V'(x)$. $\square$

**Lema 2 (captura, del informe del sitio).** Sea $K(x)$ el mayor $r$ con $\prod_{i\le r}(p_i-1)\le x$ y $R(x)=\prod_{i\le K(x)}p_i/(p_i-1)$. Si $\phi(n)\le x$, entonces $n\le xR(x)$.
*Prueba.* Si $n$ tiene $r$ factores primos distintos $q_1<\dots<q_r$, entonces $\prod(q_i-1)$ divide a $\phi(n)$, luego $\prod_{i\le r}(p_i-1)\le\prod(q_i-1)\le x$ y $r\le K(x)$. Además $n/\phi(n)=\prod q_i/(q_i-1)\le R(x)$. $\square$

Para $x=10^{10}$: $K=10$ y $N_0=\lfloor 10^{10}R\rfloor=63\,312\,287\,507$. Como $xR(x)$ crece con $x$, cribar $\phi(n)$ para $n\le N_0$ da $V(x)$ exacto para **todo** $x\le10^{10}$. $V'(x)$ solo necesita $n\le x$.

## 5. Método y comprobaciones

- **A** (C, 8 hilos): criba segmentada de $n\le N_0$. Para cada primo $p\le\sqrt{N_0}$ que divide a $n$ hace $\phi\leftarrow\phi-\phi/p$, y después trata el único factor primo grande. Marca $\phi(n)\le 10^{10}$ en un mapa de bits compartido con OR atómico. Procesa $n$ por fases que acaban en cada punto $g$ de la tabla; al acabar la fase, $V'(g)$ es el número de bits. Al final cuenta los bits $\le g$, que dan $V(g)$. Tardó 392 s en total y 65 s hasta $n=10^{10}$, con unos 1,4 GB.
- **B** (C, 1 hilo, escrito por separado): $\phi(n)=\prod(p-1)p^{e-1}$ a partir de la factorización de la criba, sin atómicos y con mapas indexados por bytes. Cuenta cada valor nuevo en el momento en que aparece, guardando un bit $J(n)$, y luego recorre **todos** los enteros $x\le10^{10}$ para obtener $V(x)$, $V'(x)$ y los extremos. Compara fracciones de forma exacta, con productos de 128 bits. Tardó 625 s, con unos 3,7 GB.
- **C** (Python, definición literal): $\phi$ por división por tentativa. Calcula $V$ con la cota $m\le 2x^2$ (pues $\phi(m)\ge\sqrt{m/2}$), que no usa el lema 2. Solo para $x\le1000$.

Comprobaciones:
1. A y B dan los mismos $V'(g)$ y $V(g)$ en todos los $g\in\{1,2,5\}\cdot10^k$, $g\le10^{10}$. B obtiene además $V'(g)$ por dos vías internas (la cuenta incremental y la suma de $J$), que coinciden.
2. Los dos reproducen toda la tabla del informe del sitio hasta $10^7$. B reproduce también sus dos extremos en $[10^6,10^7]$.
3. $V(10^k)$ ($k\le10$) coincide con A221283. Los demás valores de $V$ coinciden con el paquete #416 del sitio (todos los $g\le10^9$) y con la tabla de Zeraoulia ($2\cdot10^9$ y $5\cdot10^9$).
4. C coincide con los 1000 primeros términos de A061070, y A y B coinciden con C en los puntos de la tabla hasta 1000.
5. $V'(10^6)$, $V'(10^7)$ y $V'(10^8)$ coinciden con los $N_0$ del paquete #416 del sitio.
6. Los extremos los calcula solo B. Su recorrido reproduce los dos extremos del sitio en $[10^6,10^7]$, y A recalcula por su cuenta $V(x)$ y $V'(x)$ en los seis puntos extremales nuevos, con los mismos valores.

## 6. Observación (c): el cociente sube despacio, y por qué el cálculo no puede decidir

En las potencias de 10, $V/V'$ vale 1,099615 ($10^6$), 1,100000, 1,100567, 1,101089 y 1,101433 ($10^{10}$). Los mínimos por década también crecen. Esto no prueba nada sobre el límite.

Contexto (c): el preprint de OpenAI «An asymptotic formula for the number of totients» (25-09-2026), que este sitio refereó para #416 el 21-10-2026 (/day/416-openai-totient-count-asymptotic-refereed), afirma, con prueba en Lean, dos cosas. Primera, $V(x)\sim(x/\log x)\,G_m\,A(1;\theta)$. Segunda, para cada $k\ge1$, $N_k(x)=(x/\log x)\,G_m\,(A(f_k;\theta)+o(1))$, donde $N_k(x)=\#\{v\le x: kx<\ell(v)\le(k+1)x\}$. La fase es $\theta(x)=\{(\log_3x-\log_4x)/\lambda\}$ con $\lambda=0{,}61138\ldots$. Por el lema 1, $E(x)=\sum_{k\ge1}N_k(x)$. Si la suma pudiera tomarse término a término (por ejemplo si $\ell(d)/d$ estuviera acotado; si no lo está es justo la pregunta abierta #51), se tendría $V/V'=A(1;\theta)/\bigl(A(1;\theta)-\sum_kA(f_k;\theta)\bigr)+o(1)$, y el límite existiría si y solo si ese cociente no depende de $\theta$. No he comprobado esta deducción en detalle.

Lo que sí es un cálculo directo de la fórmula de $\theta$: entre $10^6$ y $10^{10}$, $\theta(x)$ solo recorre $[0{,}6356;\,0{,}6509]$ (el mínimo está en $x=e^{e^e}\approx3{,}8\cdot10^6$), y completar un periodo desde $10^6$ exigiría llegar a $x\approx10^{152\,196}$. Por eso ningún cálculo factible puede ver esa dependencia de la fase. Dentro de ese marco (c), la subida observada no se debe a la fase sino a los términos $o(1)$.

## 7. Qué queda abierto

La existencia del límite (y su valor). Este envío solo da datos exactos nuevos y los extremos por década.

## 8. Reproducir

```
cc -O3 -o vA vA.c -lpthread && ./vA 10000000000 63312287507 8
cc -O3 -o vB vB.c && ./vB 10000000000 63312287507
python3 vC.py 1000 c.txt
```

Para la comprobación 6 usé `vA2`, que es `vA.c` con una sola línea cambiada: los puntos de evaluación se leen de la línea de órdenes (`./vA2 10000000000 63312287507 8 10168541 86133490 100054243 960724576 1029994379 9999618160`).

### vA.c
```c
/* Method A: V'(x)=#{phi(m): m<=x} and V(x)=#{phi(m)<=x} by a parallel segmented sieve.
   phi via ph=n, ph-=ph/p for each prime p|n (p<=sqrt), then the one large prime factor.
   Values <= X are marked in a shared bitmap with atomic OR.
   usage: vA X N threads   (sieve n=1..N; V'(g) reported for grid g<=min(X,N);
                            V(g) reported only when N >= floor(g*R(g)) [capture lemma]) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 X, N; static int T; static u64 *bm; static u64 nw;
static u64 *pr; static size_t np;
static volatile u64 next_seg, phase_hi, phase_lo;
#define S (1u<<20)
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static void seg(u64 lo,u64 hi,u64*ph,u64*rem){ /* n in [lo,hi) */
  u64 len=hi-lo;
  for(u64 i=0;i<len;i++){ph[i]=lo+i;rem[i]=lo+i;}
  for(size_t j=0;j<np;j++){u64 p=pr[j]; if(p*p>=hi) { if(p*p>hi-1) break; }
    u64 m=(lo+p-1)/p*p;
    for(;m<hi;m+=p){u64 i=m-lo; ph[i]-=ph[i]/p; u64 r=rem[i]/p; while(r%p==0) r/=p; rem[i]=r;}
  }
  for(u64 i=0;i<len;i++){ u64 r=rem[i]; if(r>1) ph[i]-=ph[i]/r; u64 v=ph[i];
    if(v<=X) __atomic_fetch_or(&bm[v>>6],1ull<<(v&63),__ATOMIC_RELAXED);}
}
static void* worker(void*a){ u64*ph=malloc(S*8),*rem=malloc(S*8);
    for(;;){ u64 s=__atomic_fetch_add(&next_seg,S,__ATOMIC_RELAXED); u64 lo=phase_lo+s; if(lo>phase_hi) break;
      u64 hi=lo+S; if(hi>phase_hi+1) hi=phase_hi+1; seg(lo,hi,ph,rem);}
  free(ph);free(rem);return 0;}
static u64 popc_upto(u64 g){ /* bits 1..g */ u64 c=0,w=g>>6; for(u64 i=0;i<w;i++) c+=__builtin_popcountll(bm[i]);
  u64 b=(g&63)+1; u64 mask=(b==64)?~0ull:((1ull<<b)-1); c+=__builtin_popcountll(bm[w]&mask); return c - (bm[0]&1);}
static u64 mix(u64 z){z+=0x9e3779b97f4a7c15ull;z=(z^(z>>30))*0xbf58476d1ce4e5b9ull;z=(z^(z>>27))*0x94d049bb133111ebull;return z^(z>>31);}
static u64 hash_upto(u64 g){ u64 h=0,w=g>>6; for(u64 i=0;i<=w;i++){u64 x=bm[i]; if(i==w){u64 b=(g&63)+1; if(b<64) x&=(1ull<<b)-1;} if(i==0) x&=~1ull; h+=mix(x^(i*0x632be59bd9b4e019ull));} return h;}
static int smallp[]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
static u64 N0(u64 g){ u128 num=1,den=1; u64 prodm1=1; for(int i=0;i<16;i++){u64 q=smallp[i]; if((u128)prodm1*(q-1)>g) break; prodm1*=q-1; num*=q; den*=q-1;}
  return (u64)((u128)g*num/den);}
int main(int c,char**v){ X=strtoull(v[1],0,10); N=strtoull(v[2],0,10); T=atoi(v[3]);
  nw=X/64+2; bm=calloc(nw,8); if(!bm){fprintf(stderr,"oom\n");return 1;}
  u64 L=1; while(L*L<=N) L++; char*cp=calloc(L+1,1); for(u64 i=2;i<=L;i++) if(!cp[i]){ for(u64 j=i*i;j<=L;j+=i) cp[j]=1;}
  pr=malloc(8*(L+1)); np=0; for(u64 i=2;i<=L;i++) if(!cp[i]) pr[np++]=i;
  u64 grid[200]; int ng=0; for(u64 d=1; d<=X && ng<190; d*=10){ u64 m[3]={1,2,5}; for(int k=0;k<3;k++){u64 g=d*m[k]; if(g<=X) grid[ng++]=g; if(d>X/10 && k==2) break;} if(d>X/10) break;}
  pthread_t th[64];
  double t0=now(); u64 lo=1;
  for(int j=0;j<=ng;j++){ u64 hi = (j<ng)?grid[j]:N; if(j<ng && hi>N) continue; if(hi<lo) continue;
    phase_lo=lo; phase_hi=hi; next_seg=0; for(int i=0;i<T;i++) pthread_create(&th[i],0,worker,0); for(int i=0;i<T;i++) pthread_join(th[i],0); lo=hi+1;
    if(j<ng) printf("Vp %llu %llu hash %016llx t=%.1f\n",(unsigned long long)hi,(unsigned long long)popc_upto(hi),(unsigned long long)hash_upto(hi),now()-t0);
    fflush(stdout);}
  for(int j=0;j<ng;j++){ u64 g=grid[j]; u64 need=N0(g); if(N>=need) printf("V %llu %llu N0=%llu\n",(unsigned long long)g,(unsigned long long)popc_upto(g),(unsigned long long)need); else printf("V %llu uncertified N0=%llu\n",(unsigned long long)g,(unsigned long long)need);}
  printf("hashX %016llx total %.1fs\n",(unsigned long long)hash_upto(X),now()-t0); return 0;}
```

### vB.c
```c
/* Method B (written separately from vA.c): single thread, no atomics.
   phi(n) = prod (p-1) p^(e-1) built from the factorisation found by a segmented sieve.
   Byte-addressed bitmaps.  Vb: values v<=X hit by phi(n), n<=N.  Pb: values hit by n<=current.
   J (if X<=4e9): J[n]=1 iff phi(n) is a value not attained by any m<n, so V'(x)=sum_{n<=x} J[n].
   Then a sweep over every integer x<=X gives V(x), V'(x) and exact extremes of V/V' per decade.
   usage: vB X N   (V reported only if N >= floor(X*R(X)) checked by the caller) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128; typedef uint8_t u8;
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
#define SEG (1u<<18)
int main(int c,char**v){ u64 X=strtoull(v[1],0,10), N=strtoull(v[2],0,10); int wantJ = X<=10000000000ull;
  u8 *Vb=calloc(X/8+1,1), *Pb=calloc(X/8+1,1), *J= wantJ? calloc(X/8+1,1):0;
  if(!Vb||!Pb||(wantJ&&!J)){fprintf(stderr,"oom\n");return 1;}
  u64 L=1; while((L+1)*(L+1)<=N) L++;              /* L = floor(sqrt N) */
  u8*comp=calloc(L+2,1); u64*P=malloc(8*(L+2)); u64 np=0;
  for(u64 i=2;i<=L;i++){ if(!comp[i]){P[np++]=i; for(u64 j=i*i;j<=L;j+=i) comp[j]=1;} }
  u64 *ph=malloc(8*SEG), *rm=malloc(8*SEG); u64 newcnt=0; double t0=now();
  u64 nextgrid=10; 
  for(u64 lo=1; lo<=N; lo+=SEG){ u64 hi=lo+SEG-1; if(hi>N) hi=N; u64 len=hi-lo+1;
    for(u64 i=0;i<len;i++){ph[i]=1; rm[i]=lo+i;}
    for(u64 j=0;j<np && P[j]*P[j]<=hi; j++){ u64 p=P[j]; u64 st=lo%p? lo+(p-lo%p): lo;
      for(u64 m=st;m<=hi;m+=p){ u64 i=m-lo, r=rm[i]/p, f=p-1; while(r%p==0){r/=p; f*=p;} rm[i]=r; ph[i]*=f; } }
    for(u64 i=0;i<len;i++){ if(rm[i]>1) ph[i]*=rm[i]-1; u64 n=lo+i, w=ph[i];
      if(w<=X){ Vb[w>>3]|=(u8)(1u<<(w&7));
        if(n<=X){ u8 b=(u8)(1u<<(w&7)); if(!(Pb[w>>3]&b)){ Pb[w>>3]|=b; newcnt++; if(wantJ) J[n>>3]|=(u8)(1u<<(n&7)); } } }
      if(n<=X && (n==nextgrid || n==X)){ printf("Vp %llu %llu t=%.1f\n",(unsigned long long)n,(unsigned long long)newcnt,now()-t0); fflush(stdout);
        nextgrid = (nextgrid%10==0 && (nextgrid/10)%1==0) ? nextgrid : nextgrid; 
        { u64 d=1; while(d*10<=nextgrid) d*=10; u64 m=nextgrid/d; nextgrid = (m==1)? 2*d : (m==2)? 5*d : 10*d; } }
    } }
  printf("sieve done t=%.1f\n",now()-t0);
  /* sweep */
  u64 Vx=0, Vpx=0; u64 dec_lo=1;
  u64 bn=0,bd=1,bx=0, sn=1,sd=0,sx=0; /* max = bn/bd at bx, min = sn/sd at sx (sd=0 means +inf) */
  for(u64 x=1;x<=X;x++){ if(Vb[x>>3]&(1u<<(x&7))) Vx++; if(wantJ && (J[x>>3]&(1u<<(x&7)))) Vpx++;
    if(!wantJ) continue;
    if(x>=dec_lo){ if((u128)Vx*bd > (u128)bn*Vpx){bn=Vx;bd=Vpx;bx=x;} if(sd==0 || (u128)Vx*sd < (u128)sn*Vpx){sn=Vx;sd=Vpx;sx=x;} }
    if(x==dec_lo*10 || x==X){ printf("range [%llu,%llu]: min %llu/%llu at %llu ; max %llu/%llu at %llu\n",(unsigned long long)dec_lo,(unsigned long long)x,
        (unsigned long long)sn,(unsigned long long)sd,(unsigned long long)sx,(unsigned long long)bn,(unsigned long long)bd,(unsigned long long)bx);
      dec_lo=x; bn=Vx;bd=Vpx;bx=x; sn=Vx;sd=Vpx;sx=x; }
    { u64 d=1; while(d*10<=x) d*=10; if(x==d||x==2*d||x==5*d) printf("grid %llu V=%llu Vp=%llu\n",(unsigned long long)x,(unsigned long long)Vx,(unsigned long long)Vpx); } }
  if(!wantJ){ for(u64 g=10; g<=X; ){ u64 cnt=0; for(u64 x=1;x<=g;x++) if(Vb[x>>3]&(1u<<(x&7))) cnt++; printf("Vgrid %llu %llu\n",(unsigned long long)g,(unsigned long long)cnt); g*=10; } }
  printf("total t=%.1f\n",now()-t0); return 0; }
```

### vC.py
```python
# Method C: literal definitions, small x.  phi by trial-division factorisation.
# V(x) uses the cutoff m <= 2x^2 (phi(m) >= sqrt(m/2)), not the capture lemma used by A and B.
import sys
def phi(m):
    r=m; n=m; p=2
    while p*p<=n:
        if n%p==0:
            while n%p==0: n//=p
            r-=r//p
        p+=1
    if n>1: r-=r//n
    return r
X=int(sys.argv[1]); M=2*X*X
vals=[0]*(M+1)
for m in range(1,M+1): vals[m]=phi(m)
seen=set(); Vp=[0]*(X+1)
for x in range(1,X+1):
    seen.add(vals[x]); Vp[x]=len(seen)
tot=set(v for v in vals[1:] if v<=X)
V=[0]*(X+1); c=0
for x in range(1,X+1):
    if x in tot: c+=1
    V[x]=c
for g in [10,20,50,100,200,500,1000]:
    if g<=X: print('grid',g,'V=%d'%V[g],'Vp=%d'%Vp[g])
open(sys.argv[2],'w').write('\n'.join('%d %d %d'%(x,V[x],Vp[x]) for x in range(1,X+1)))
```

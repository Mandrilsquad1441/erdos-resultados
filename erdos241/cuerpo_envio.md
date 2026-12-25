# Erdős #241: cotas nuevas para el diámetro mínimo de un conjunto $B_3$ de $k$ elementos, $k=29,\dots,48$, con testigos explícitos

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos241 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: cotas superiores con testigos explícitos que cualquiera comprueba con un programa corto. **No** toca la pregunta asintótica $f(N)\sim N^{1/3}$. Mejora las dos últimas filas de la tabla 2 de O'Bryant ($k=29$ y $k=30$) y extiende la tabla hasta $k=48$. Uso el mismo método que O'Bryant, con valores de $q$ más grandes. El mérito es solo de cálculo.

## 1. Enunciado y notación

$A\subset\mathbb Z$ es un conjunto $B_3$ si las sumas $a+b+c$ con $a\le b\le c$ en $A$ (se permiten repeticiones) son todas distintas. Las únicas coincidencias permitidas son las triviales, que permutan los sumandos. Un conjunto de $k$ elementos tiene $\binom{k+2}{3}$ sumas así. $f(N)$ es el mayor $|A|$ con $A\subseteq\{1,\dots,N\}$ (OEIS A387704), y Erdős pregunta si $f(N)\sim N^{1/3}$.

$D(k)$ es el menor diámetro $\max A-\min A$ de un conjunto $B_3$ de $k$ elementos, contado desde 0 como en OEIS A227358 ($A\subseteq\{0,\dots,D(k)\}$). O'Bryant escribe $R_3^{-1}(k)$ para el menor $n$ tal que hay un $B_3$ de $k$ elementos en $[1,n]$, así que $R_3^{-1}(k)=D(k)+1$. Además, $f(N)\ge k$ si y solo si $N\ge D(k)+1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Valores exactos** (A227358): $D(1..10)=0,1,4,11,23,45,82,129,208,309$ (Tromp 2013; O'Bryant los recalcula hasta $k\le9$). $D(11)=445$ (Kwaczyński 2026, búsqueda exhaustiva, Zenodo 10.5281/zenodo.23132452, enlazada desde A227358).
- **$k=12$**: $D(12)\le670$ (neoazazel, envío 2tdj2w de este sitio, 24-12-2026, VERIFIED). Antes estaban $D(12)\le709$ (repositorio `shanjiushanben-bit/erdos-241-b3-lean4-`, $R(12)\le710$) y $D(12)\le737$ (O'Bryant).
- **$k=13,\dots,28$**: tabla 2 de K. O'Bryant, *Constructing thick $B_h$-sets*, arXiv:2308.12406v2. La versión publicada es J. Integer Seq. 27 (2024), art. 24.1.2, cuyo resumen habla de $k\le28$ para $h=3$. Toma el mínimo sobre las ventanas de $k$ elementos cíclicamente consecutivos de todas las dilataciones de los conjuntos de Bose–Chowla y de Singer con $q$ pequeño. En notación $D=R_3^{-1}-1$ da: 1013, 1235, 1873, 2070, 2391, 2959, 3678, 4325, 5848, 6211, 6996, 8009, 8853, 10176, 12087, 13431.
- **$k=29$ y $30$**: la misma tabla solo trae la columna de Bose, $R_3^{-1}\le15544$ ($q=29$) y $\le17999$ ($q=31$), es decir $D(29)\le15543$ y $D(30)\le17998$. La columna de Singer está vacía en esas dos filas.
- **$k\ge31$**: no encontré ninguna cota publicada con valores concretos.
- **Dónde busqué:** la página del problema en erdosproblemaday.com y sus 7 envíos (el informe /report/241 no existe); OEIS A227358 y A387704 (datos, b-files, comentarios, enlaces); arXiv 2308.12406v2 y la página del JIS; el registro de Zenodo de Kwaczyński; GitHub, buscando repositorios «B3 set» y «erdos 241» y leyendo los árboles y README de `itsfinidi/erdos-241-b3-sets`, `shanjiushanben-bit/erdos-241-b3-lean4-`, `cobybAI/erdos-241-autoconvolution`, `Svyable/green-b3`, `laughingbear/erdos-241-lean` y `vibemathing`; los issues de teorth/erdosproblems; la wiki de plasma-ai/erdos (E0241); MathMining (filas de #241, ninguna de Juan Beltran); y una búsqueda web general.
- **Lo que no leí:** erdosproblems.com ni su foro. No puedo descartar que allí haya tablas que no encontré.

**Lo nuevo es** la tabla de cotas superiores $D(k)$ con testigos explícitos para $k=29,\dots,48$ (resultado 1): mejora las dos últimas filas de la tabla 2 de O'Bryant ($k=29$ y $30$) y da los primeros valores concretos para $31\le k\le48$. **Ya era público**: los valores exactos $D(k)$ para $k\le11$, las cotas para $k=12,\dots,28$ (O'Bryant; neoazazel para $k=12$) y el método (ventanas de dilataciones de conjuntos de Bose–Chowla y de Singer), que es el de O'Bryant con $q$ más grandes; la tabla de control del resultado 2 solo reproduce valores publicados.

## 3. Resultados

### Resultado 1 (d, comprobable por (a)): cotas nuevas

Con * marco las cotas que no encontré publicadas. Todas son nuevas.

| $k$ | $D(k)\le$ | $R_3^{-1}(k)\le$ | origen | mejor cota publicada que encontré |
|---|---|---|---|---|
| 29 | **15504** * | 15505 | Singer $q=29$ | 15543 (O'Bryant, Bose $q=29$) |
| 30 | **16785** * | 16786 | Singer $q=29$ | 17998 (O'Bryant, Bose $q=31$) |
| 31 | 18978 * | 18979 | Singer $q=31$ | ninguna |
| 32 | 19909 * | 19910 | Singer $q=31$ | ninguna |
| 33 | 22583 * | 22584 | Singer $q=32$ | ninguna |
| 34 | 28564 * | 28565 | Singer $q=37$ | ninguna |
| 35 | 29678 * | 29679 | Singer $q=37$ | ninguna |
| 36 | 32219 * | 32220 | Singer $q=37$ | ninguna |
| 37 | 33991 * | 33992 | Singer $q=37$ | ninguna |
| 38 | 36033 * | 36034 | Singer $q=37$ | ninguna |
| 39 | 41759 * | 41760 | Singer $q=41$ | ninguna |
| 40 | 44848 * | 44849 | Singer $q=41$ | ninguna |
| 41 | 47928 * | 47929 | Singer $q=41$ | ninguna |
| 42 | 50914 * | 50915 | Singer $q=41$ | ninguna |
| 43 | 54823 * | 54824 | Singer $q=43$ | ninguna |
| 44 | 58450 * | 58451 | Singer $q=43$ | ninguna |
| 45 | 67315 * | 67316 | Bose $q=47$ | ninguna |
| 46 | 70046 * | 70047 | Bose $q=47$ | ninguna |
| 47 | 73644 * | 73645 | Singer $q=47$ | ninguna |
| 48 | 77484 * | 77485 | Singer $q=47$ | ninguna |

Por tanto $f(N)\ge29$ para $N\ge15505$ y $f(N)\ge30$ para $N\ge16786$, y lo mismo en cada fila. El salto entre $k=33$ y $k=34$ se debe a que no hay potencias de primo entre 32 y 37: el conjunto de Singer con $q=32$ tiene 33 elementos.

Testigos para las dos filas que mejoran la tabla publicada. Los 37 testigos ($k=12,\dots,48$) están en `datos/testigos.txt`.

- $k=29$, diámetro 15504: {0, 30, 224, 432, 963, 1000, 1593, 1925, 2315, 2466, 2616, 4734, 4967, 5420, 5479, 6655, 7450, 9377, 9702, 10549, 10589, 10708, 11450, 11594, 12898, 13448, 13859, 14425, 15504}
- $k=30$, diámetro 16785: {0, 142, 325, 1672, 1923, 2158, 2831, 4015, 4395, 4708, 5078, 5770, 7842, 7846, 8550, 9153, 10208, 10790, 10812, 11200, 11543, 13644, 14176, 14600, 14981, 15114, 15147, 16137, 16373, 16785}

### Resultado 2 (d): control con la tabla publicada

El mismo programa reproduce **exactamente** la tabla 2 de O'Bryant para $k=12,\dots,28$: da $D=737,1013,\dots,13431$, siempre $R_3^{-1}-1$, y en cada fila gana el mismo tipo de construcción (Bose o Singer) que en la tabla publicada. También reproduce su columna de Bose para $k=29,30$ (Bose $q=29$ da 15543 y Bose $q=31$ da 17998). Así que las convenciones coinciden, y la mejora en $k=29,30$ viene solo de la columna de Singer, que O'Bryant no calculó para esas filas.

## 4. Pruebas

**Lema (a).** Sea $M\ge1$ y $S\subset\mathbb Z/M$ un conjunto $B_3$ módulo $M$, es decir, multiconjuntos distintos $\{x,y,z\}\subseteq S$ dan sumas distintas mod $M$.
- (i) Para cada $u$ con $\gcd(u,M)=1$, $uS$ también es $B_3$ mod $M$.
- (ii) Si $W\subset\mathbb Z$ tiene elementos con restos distintos mod $M$, todos en $S$, entonces $W$ es $B_3$ en $\mathbb Z$.

*Prueba.* (i) $x\mapsto ux$ es una biyección de $\mathbb Z/M$ que respeta las sumas. (ii) Si $a+b+c=d+e+f$ en $\mathbb Z$, la igualdad vale mod $M$. Como $S$ es $B_3$ mod $M$, los multiconjuntos de restos coinciden, y como los restos de $W$ son distintos, también coinciden los multiconjuntos de enteros. $\square$

Los conjuntos de partida son los de Bose–Chowla, $\{\log_\theta(\gamma+c):c\in\mathbb F_q\}$ mod $q^3-1$, con $\theta$ primitivo y $\gamma\in\mathbb F_{q^3}$ de grado 3 sobre $\mathbb F_q$; y los de Singer, $\{\log_\theta(\gamma+c):c\in\mathbb F_q\}\cup\{0\}$ mod $(q^4-1)/(q-1)$, con $\gamma\in\mathbb F_{q^4}$ de grado 4. Que sean $B_3$ es un teorema clásico (b), pero **las cotas no dependen de él**. El programa comprueba directamente la propiedad mod $M$ para cada conjunto que usa, y además cada testigo final se comprueba en $\mathbb Z$ con dos programas independientes. Una cota $D(k)\le d$ queda probada en cuanto un conjunto concreto de $k$ enteros en $[0,d]$ pasa esa comprobación finita (a).

## 5. Método y comprobaciones

- **`gfsets2.c`** (C, 1 hilo) hace lo siguiente:
  - Construye $\mathbb F_{p^N}$ con un polinomio primitivo, buscado al azar con semilla fija.
  - Para cada $\gamma$ fuera del subcuerpo correspondiente forma el conjunto de Bose ($q$ elementos) o de Singer ($q+1$), y quita los repetidos salvo traslación.
  - **Comprueba que el conjunto es $B_3$ mod $M$**, enumerando sus $\binom{n+2}{3}$ sumas.
  - Para cada $u$ coprimo con $M$, ordena $uS$ mod $M$ y recorre todas las ventanas de $k$ elementos cíclicamente consecutivos. Se queda con las 8 de menor diámetro para cada $k$.
- **Barrido:**
  - $q\in\{11,13,16,17,19,23,25,27,29,31\}$ (Bose y Singer) y Bose $q=32$, para $k=12..32$.
  - Singer $q=32$, y $q\in\{37,41,43,47,49\}$ (Bose y Singer), para $k=29..48$.
  - Ningún barrido llegó a su límite de tiempo, así que todos recorrieron todos los $\gamma$. Los tiempos están en `datos/gf_log.txt`; el más largo es de 251 s (Singer $q=49$).
- **`mktable.py`** toma el mínimo para cada $k$ y escribe `datos/testigos.txt`.
- **Comprobación 1:** `check_b3.py` (Python) enumera las sumas con `itertools.combinations_with_replacement` y comprueba que no se repite ninguna, con un `set`. También comprueba $k$, que el mínimo es 0 y que el máximo es el diámetro anunciado.
- **Comprobación 2:** `check_b3.c` (C, escrito aparte) ordena las $\binom{k+2}{3}$ sumas y compara cada una con la siguiente.
- **Resultado:** los dos aceptan los 37 testigos ($k=12..48$), con 0 fallos.
- **Control negativo:** `datos/control_negativo.txt` contiene dos variantes del testigo de $k=30$. Una cambia 1672 por 508, lo que crea $0+142+508=0+325+325$; la otra repite un elemento. Los dos programas rechazan ambas.
- **Control con la literatura:** ver el resultado 2.
- **Reproducción:** ejecuté `run_all.sh` desde cero en una carpeta limpia (15 min en 1 hilo). Dio un `testigos.txt` idéntico byte a byte al de `datos/`.

## 6. Qué queda abierto

- La pregunta $f(N)\sim N^{1/3}$ queda igual. Estas cotas son datos finitos.
- Las cotas algebraicas no son óptimas: en $k=12$, búsquedas por ordenador de otros ya bajaron de 737 a 709 y después a 670. Casi seguro se pueden mejorar todas.
- Intentos sin éxito (d), anotados para que nadie los repita:
  - Búsqueda tabú, sola y combinada con LNS, en ejecuciones de 3 a 6 minutos. Los objetivos fueron 669 para $k=12$ (desde el conjunto de diámetro 670 de 2tdj2w), 1012 para $k=13$ y 1872 para $k=15$ (estos dos, desde las mejores ventanas algebraicas). No encontró ningún testigo; el mejor estado tenía entre 1 y 3 pares de sumas repetidas. Desde puntos aleatorios solo llegó a 775 ($k=12$) y 1134 ($k=13$). El recocido simulado fue peor.
  - Añadir un elemento a cada uno de los 46 conjuntos de 12 elementos de 2tdj2w, con diámetro total $\le1012$, es imposible (búsqueda exhaustiva).
  - En la mejor ventana de 13 elementos probé a quitar $r\le5$ elementos y recolocarlos de todas las formas posibles con diámetro $\le1012$. No hay ninguna solución.
  - Completar de forma exhaustiva ventanas de Singer de $k-r$ elementos con $r$ elementos libres:
    - $k=12$, $q=11$, $r\le4$, $T=669$;
    - $k=13$, $q=13$, $r\le4$, $T=1012$;
    - $k=15,18,19,21,27,29,34$, con $r=1$ sobre los conjuntos de Singer completos de $k-1$ elementos. En cada caso $T$ es la mejor cota menos 1: la publicada, o la de la tabla de arriba para $k=29,34$. Para $k=15$, lo mejor que se alcanza así es 2009, frente a 1873.
    
    Ninguno dio soluciones.
  - Según el estimador de Knuth, una búsqueda exhaustiva de 12 elementos con los dos extremos fijados en $\{0,L\}$ tiene unos $1{,}6\cdot10^{14}$ nodos para $L=669$ y $4{,}8\cdot10^{10}$ para $L=450$. Ni el valor exacto de $D(12)$ ni una cota inferior que no sea trivial ($D(12)\ge446$) están al alcance con un portátil.

## 7. Reproducir

```
cd codigo && sh run_all.sh      # unos 15 min en 1 hilo; escribe out/testigos.txt
python3 check_b3.py ../datos/testigos.txt
cc -O2 -o check_b3 check_b3.c && ./check_b3 ../datos/testigos.txt
```

Para comprobar los testigos basta con cualquiera de los dos verificadores; no hace falta volver a hacer el barrido.

### check_b3.py
```python
import sys, itertools
def check(A):
    A = sorted(A); k = len(A)
    if len(set(A)) != k: return False, "repeated element"
    sums = [a+b+c for a,b,c in itertools.combinations_with_replacement(A,3)]
    if len(sums) != (k+2)*(k+1)*k//6: return False, "count"
    if len(set(sums)) != len(sums): return False, "collision"
    return True, "ok"
bad = 0; n = 0
for line in open(sys.argv[1]):
    line=line.strip()
    if not line or line.startswith('#'): continue
    head, _, tail = line.partition(':')
    k, span = map(int, head.split())
    A = list(map(int, tail.split()))
    ok, why = check(A)
    ok = ok and len(A)==k and min(A)==0 and max(A)==span
    n += 1
    if not ok: bad += 1; print("FAIL", line, why)
print(f"checked {n} sets, failures {bad}")
```

### check_b3.c
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int cmpl(const void*a,const void*b){long x=*(const long*)a,y=*(const long*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char line[1<<16]; int n=0,bad=0;
  while(fgets(line,sizeof line,f)){
    if(line[0]=='#'||line[0]=='\n') continue;
    int k; long span; char *c=strchr(line,':'); if(!c) continue; if(sscanf(line,"%d %ld",&k,&span)!=2) continue;
    long A[256]; int m=0; char*p=c+1; char*e; while(1){ long v=strtol(p,&e,10); if(e==p) break; A[m++]=v; p=e; }
    n++; int ok=(m==k);
    qsort(A,m,sizeof(long),cmpl); if(A[0]!=0||A[m-1]!=span) ok=0; for(int i=1;i<m;i++) if(A[i]==A[i-1]) ok=0;
    long cnt=(long)m*(m+1)*(m+2)/6; long *S=malloc(sizeof(long)*cnt); long t=0;
    for(int i=0;i<m;i++)for(int j=i;j<m;j++)for(int l=j;l<m;l++) S[t++]=A[i]+A[j]+A[l];
    qsort(S,t,sizeof(long),cmpl); for(long i=1;i<t;i++) if(S[i]==S[i-1]){ok=0;break;}
    free(S); if(!ok){bad++; printf("FAIL k=%d span=%ld\n",k,span);} }
  printf("checked %d sets, failures %d\n",n,bad); return bad!=0;
}
```

El generador (`gfsets2.c`), `mktable.py` y `run_all.sh` están en `codigo/`. La salida completa del barrido está en `datos/gf_salida.txt`.

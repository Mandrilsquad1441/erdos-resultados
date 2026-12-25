# Erdős #1157: valores exactos que cierran los siete intervalos abiertos de la tabla 4-uniforme pública, y valores nuevos más allá

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1157 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (valores exactos finitos por búsqueda exhaustiva, con testigos y listas completas de extremales). No dice nada sobre el comportamiento asintótico de $\mathrm{ex}_r(n,\mathcal F)$.

## 1. Enunciado y notación

Sea $\mathcal F$ la familia de todas las $r$-gráficas con $k$ vértices y $s$ aristas. Para $n\ge k$, una $r$-gráfica contiene un miembro de $\mathcal F$ si y solo si algún conjunto de $k$ vértices contiene al menos $s$ aristas. Escribo, como en las tablas públicas citadas abajo,
$$f_r(n;k,s)=\mathrm{ex}_r(n,\mathcal F)=\max\{|E|:\ \text{todo conjunto de } k \text{ vértices contiene} \le s-1 \text{ aristas}\}.$$
Llamo *buena* a una $r$-gráfica así. Para $n<k$ uso la convención de las tablas públicas: $f_r(n;k,s)=\min\{\binom nr,s-1\}$ (todo el conjunto cuenta como un $k$-conjunto). Los vértices se escriben en hexadecimal ($a=10,\dots,e=14$) y cada palabra es una arista.

## 2. Qué se sabía (búsquedas del 25-12-2026, 11:00–11:55 CET)

- **Envíos de este sitio sobre #1157** (los cuatro VERIFIED; no hay informe del sitio): 7637wy (jartox11, fórmula exacta para $k>(r-1)s$), e6aqxe (backlands420, tablas $r=3$ de la familia $(k+2,k)$: $(5,3),(6,4),(7,5),(8,6)$ hasta $n=14$–$15$), ftvgv6 (Bitmatico, fórmula para $k=n-h$, $s=\binom kr-t+1$, $t\ge h$, $n\ge r(t+2h)/2$). El cuarto, tpj3pw (Bitmatico, publicado el 24-12-2026 y revisado el 25-12-2026), extiende ftvgv6 en el régimen $k=n-h$: da el valor exacto en más intervalos de $n$ cuando $3\mid r$, y una cota superior $\binom nr-(t+2h+d)$ para todo $r$. Lo vi después de mi búsqueda; tampoco toca nuestros parámetros. Su cota superior es trivial aquí; por ejemplo, para $f_3(10;9,7)$ da $\le 39$, frente a nuestro valor 8. Ninguna de estas fórmulas cubre los parámetros de este envío: en todas mis familias $k\le(r-1)s$, y la condición $n\ge r(t+2h)/2$ falla porque $t$ es grande (por ejemplo $t=13$ para $(r,k,s)=(4,6,3)$).
- **backlands420**, github.com/backlands420/erdos-1157-f16-5-3 (25-12): $f_3(16;5,3)=45$.
- **Aleznox**, github.com/Aleznox/erdos-1157 (25-12-2026, 15:14 UTC, después de mi búsqueda): un testigo de 30 ternas que da $f_3(15;7,5)\ge30$. Es el mismo valor que ya publicó rolottr (abajo) y no toca ningún valor nuevo de este envío.
- **rolottr**, github.com/rolottr/erdos-1157-4uniform-and-n15-exact (25-12-2026, 04:42 UTC; no enviado a este sitio cuando escribo): $f_3(15;7,5)=30$, $f_3(15;8,6)=25$, $f_3(16;6,4)\ge39$, y la **primera tabla 4-uniforme**: 24 valores exactos en seis familias y **siete intervalos abiertos**:
  $f_4(10;6,3)\in[22,23]$, $f_4(11;6,3)\in[32,36]$, $f_4(11;7,3)\in[12,15]$, $f_4(10;7,4)\in[15,16]$, $f_4(12;8,4)\in[15,18]$, $f_4(11;8,5)\in[15,17]$, $f_4(12;8,5)\in[21,25]$.
  Su README dice que un MILP (HiGHS) «reporta» $f_4(11;7,3)=12$, pero no lo reclama.
- **Familia $r=3$, $(k+2,k)$ con $k\ge7$**, es decir $(9,7)$ y $(10,8)$: no encontré valores finitos. Wu–Peng (github.com/zxcipo753/brown-erdos-sos-ten-eight-three-sixteenths) tratan $(10,8)$ solo asintóticamente (afirman $|E|\le\tfrac38\binom n2$ para todo $n$; mis valores lo cumplen).
- **Busqué también**: OEIS (las sucesiones $2,4,8,14,22,32$; $2,4,6,10,12$; $3,6,10,15$; $2,3,5,6,9,13$; $3,5,8,12,15$; $4,7,11,16$ no aparecen), GitHub (repositorios «erdos 1157», «brown erdos sos», y los de rolottr, backlands420, jartox11, Aleznox, Javilop, viftode4, davidbp87-droid, zxcipo753, anemonautas), Zenodo («1157», «Brown Erdős Sós»), la wiki de plasma-ai/erdos (E1157: sin valores finitos; solo la reclamación asintótica de Chao–Huang–Liu, arXiv:2609.38115) y las filas de MathMining (3 filas sobre #1157). No leí erdosproblems.com.

## 3. Resultados

Todas las afirmaciones son (d) computacionales, con la reducción elemental (a) del §4. En la tabla, **negrita** = valor nuevo de este envío; entre paréntesis, el número de sistemas extremales salvo isomorfismo (lo dan mis dos programas, que coinciden); sin negrita = valor ya publicado por rolottr, que mis programas reproducen.

| $n$ | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|
| $f_4(n;6,3)$ | 2 | 4 | 8 | 14 (4) | **22** (3) | **32** (33) | **48** (1) | | |
| $f_4(n;7,3)$ | | 2 | 4 | 6 | 10 | **12** (1) | **15** (1) | | |
| $f_4(n;7,4)$ | | 3 | 6 | 10 | **15** (6) | **21** (14) | | | |
| $f_4(n;8,3)$ | | | 2 | 3 | 5 | 6 | 9 | 13 | **14** (1) |
| $f_4(n;8,4)$ | | | 3 | 5 | 8 | 12 | **15** (2) | **19** (3) | |
| $f_4(n;8,5)$ | | | 4 | 7 | 11 | **16** (1) | **21** | | |

**Resultado 1 (d): los siete intervalos abiertos de rolottr quedan cerrados.**
$f_4(10;6,3)=22$, $f_4(11;6,3)=32$, $f_4(11;7,3)=12$, $f_4(10;7,4)=15$, $f_4(12;8,4)=15$, $f_4(11;8,5)=16$ y $f_4(12;8,5)=21$.
En seis casos el valor es la cota inferior de rolottr y lo nuevo es la cota superior. En $f_4(11;8,5)$ la cota inferior también es nueva: el único sistema extremal (16 aristas, mejora el 15 público) es
`0245 1245 0367 1367 0238 1468 1239 0579 5689 4789 046a 157a 358a 278a 349a 269a`.
Para $f_4(12;8,5)=21$ la cota inferior es el testigo de rolottr (lo comprobé, §5); lo nuevo es que no hay 22 aristas (su cota era 25).

**Resultado 2 (d): cinco valores nuevos más allá de la tabla pública.**
$f_4(12;6,3)=48$, $f_4(12;7,3)=15$, $f_4(11;7,4)=21$, $f_4(14;8,3)=14$, $f_4(13;8,4)=19$, con un testigo en `datos/` y la lista completa de extremales. Ejemplos:
- $f_4(12;6,3)=48$, único, y alcanza la cota de promedio $\lfloor 12\cdot32/8\rfloor$: `1236 0456 0237 1457 2348 0158 0268 3568 1378 2578 4678 0149 2359 0369 2469 1279 3479 5679 1689 0789 012a 245a 346a 156a 047a 357a 267a 038a 148a 139a 059a 289a 013b 345b 146b 256b 247b 057b 367b 128b 048b 029b 159b 389b 06ab 17ab 58ab 49ab` (16-regular; cada terna en a lo sumo una arista).
- $f_4(12;7,3)=15$, único: `3458 1568 2478 0259 2369 1579 014a 246a 137a 089a 123b 067b 038b 479b 56ab`.
- $f_4(14;8,3)=14$, único: `1234 0256 1789 458a 369b 07ab 467c 038c 29ac 15bc 357d 049d 16ad 28bd`.

**Resultado 3 (d): filas nuevas $r=3$ de la familia $(k+2,k)$ con $k=7,8$** (la continuación de la tabla de backlands420, que llega a $k=6$):

| $n$ | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|
| $f_3(n;9,7)$ | 6 | **8** (4598) | **11** (31) | **13** (387) | **16** (8) | **20** (1) | **22** (6) |
| $f_3(n;10,8)$ | 7 | 7 | **9** (68367) | **12** (229) | **14** (3312) | | |

(Para $n\le k$ el valor es $\min\{\binom n3,s-1\}$ por la convención.)

**Lo nuevo es**: el cierre exacto de los siete intervalos que dejaba abiertos la primera tabla 4-uniforme (rolottr, 25-12-2026), con la cota inferior nueva $f_4(11;8,5)\ge16$ y la cota superior nueva $f_4(12;8,5)\le21$ (antes $\le25$); cinco valores 4-uniformes en $n$ que no estaban en ninguna tabla; las dos filas $r=3$ $(9,7)$ y $(10,8)$; y el número de sistemas extremales salvo isomorfismo en todos ellos. Lo ya publicado y solo reproducido aquí: los 24 valores exactos 4-uniformes de rolottr, sus testigos inferiores (en particular el de $f_4(12;8,5)\ge21$), y los valores $r=3$ de backlands420.

## 4. La reducción (a)

**Lema.** Sea $H$ buena con $m$ aristas en $n>r$ vértices. Un vértice $v$ de grado mínimo tiene grado $\le\lfloor rm/n\rfloor$, y $H-v$ es buena en $n-1$ vértices con $\ge m-\lfloor rm/n\rfloor$ aristas. Además $g(m)=m-\lfloor rm/n\rfloor$ es no decreciente en $m$.

*Prueba.* La suma de grados es $rm$. Todo $k$-conjunto de $H-v$ es un $k$-conjunto de $H$ (si $n-1<k$, el conjunto entero de $H-v$ está dentro de un $k$-conjunto de $H$). Como $r/n<1$, al pasar de $m$ a $m+1$ el suelo sube a lo sumo 1. $\square$

**Consecuencia.** Fijados $N$ y $M$, defino $L(N)=M$ y $L(n-1)=\max(0,\,L(n)-\lfloor rL(n)/n\rfloor)$. Por inducción, la lista de *todas* las $r$-gráficas buenas con $\ge L(n)$ aristas en $n$ vértices (salvo isomorfismo) se obtiene añadiendo a cada una de la lista anterior un vértice nuevo, de todas las formas posibles, y quedándose con las que son buenas, tienen $\ge L(n)$ aristas y en las que el vértice nuevo tiene grado mínimo. Al añadir el vértice basta comprobar los $k$-conjuntos que lo contienen, es decir: para cada $(k-1)$-conjunto $Q$ de vértices viejos, aristas viejas en $Q$ más aristas nuevas en $Q\cup\{v\}$ $\le s-1$. Si la lista final es vacía, $f_r(N;k,s)<M$; si no, su máximo es $f_r(N;k,s)$ y la lista contiene todos los extremales.

Poda usada en el vértice nuevo (válida porque tiene grado mínimo $d$): $d\le\lfloor r(m+d)/n\rfloor$, y cada vértice viejo debe terminar con grado $\ge d$; como cada arista nueva sube el grado de $r-1$ vértices viejos, la suma de lo que falta debe ser $\le(r-1)\cdot$(aristas nuevas que quedan).

## 5. Método y comprobaciones

1. **Programa A** (`codigo/gen1157.c`, C, enlazado con nauty 2.8.9): listas nivel a nivel; isomorfismo con la forma canónica de nauty del grafo de incidencia vértices–aristas; duplicados con una tabla hash.
2. **Programa B** (`codigo/second1157.c`, C, escrito por separado, sin nauty): misma reducción, enumeración propia de los vínculos con máscaras de bits, forma canónica propia (refinamiento de colores e individualización, mínimo sobre todas las hojas, sin poda por automorfismos) y duplicados por ordenación.
3. **A y B coinciden** en el número de clases, desglosado por número de aristas, **en todos los niveles** de cada ejecución usada para un valor de este envío (registros en `datos/logs/`). Una diferencia de isomorfismo o de enumeración se vería en algún nivel.
4. **Control con valores publicados:** A y B reproducen los 24 valores exactos 4-uniformes de rolottr (lista con $M=v$ con máximo $v$, y lista vacía con $M=v+1$, para cada uno; `datos/logs/control_rolottr.txt`). A reproduce los valores $r=3$ de backlands420 que probé, con sus números de extremales: $(5,3)$, $n=10,12$: 3 y 3; $(6,4)$, $n=9,12,13$: 1, 2, 1; $(7,5)$, $n=12,13$: 31 y 4978; $(8,6)$, $n=11,12,13$: 52, 2, 4; B coincide con A nivel a nivel en $(5,3)$, $n=10,12$; $(6,4)$, $n=12$; $(7,5)$, $n=12$; $(8,6)$, $n=13$.
5. **Programa C** (`codigo/brute1157.c`): ramificación y poda literal sobre todas las aristas, sin reducción ni isomorfismo (solo fija la primera arista). Da los mismos máximos para $f_3(8;5,3)=10$, $f_3(9;5,3)=12$, $f_3(9;6,4)=12$, $f_4(8;6,3)=8$, $f_4(9;7,3)=6$, $f_4(9;7,4)=10$, $f_4(9;8,4)=5$, $f_4(9;8,5)=7$, $f_4(10;8,3)=5$. Controla la reducción en casos pequeños.
6. **Testigos:** `codigo/check_witness.py` y `codigo/check_all_extremal.py` (Python, solo la biblioteca estándar) recorren todos los $k$-conjuntos: los 66 sistemas extremales 4-uniformes de `datos/extremales/`, un testigo por cada valor $r=3$ nuevo y el testigo de 21 aristas de rolottr para $f_4(12;8,5)$ son buenos y tienen el número de aristas indicado (0 fallos).
7. **Casos más caros:** $f_4(12;8,5)\le21$ (lista vacía con $M=22$; en el nivel 11 hay 25 574 clases con $\ge15$ aristas) tardó 735 s en A y 1030 s (595 s de CPU) en B; $f_3(15;9,7)$ tardó 226 s en A y 282 s en B; el resto, como mucho unos 60 s cada uno.
8. **Paso adversarial:** (i) para cada valor 4-uniforme nuevo, la orden con $M=v+1$ da lista vacía en A y en B (redundante con la de $M=v$, que ya lista todo lo que tiene $\ge v$ aristas); (ii) la convención para $n<k$ solo interviene en niveles intermedios, y el lema del §4 vale con ella; todos los valores reclamados tienen $n\ge k$; (iii) todos los valores nuevos cumplen la cota de promedio $f(n)\le\lfloor n\,f(n-1)/(n-r)\rfloor$ (Katona–Nemetz–Simonovits) y son no decrecientes en $n$, y los de $(10,8)$ cumplen la cota $|E|\le\frac38\binom n2$ de Wu–Peng (comprobado con `codigo/sanity.py`); (iv) siete de los valores nuevos alcanzan exactamente esa cota: $f_4(12;6,3)=48$, $f_3(n;9,7)$ para $n=10,11,13,14$ y $f_3(n;10,8)$ para $n=11,12$.
9. **Comprobación independiente** (Claude Opus 5.5).
   - Escribí dos programas propios sin leer A, B ni C: `codigo/comprobacion_independiente.c` para las cotas superiores y `codigo/comprobacion_testigos.py` para los testigos. La salida está en `datos/comprobacion_independiente.txt`.
   - El primero hace la misma reducción del §4: quita un vértice de grado mínimo y sube nivel a nivel. Fusiona los isomorfos con una forma canónica propia, sin nauty, y cuando la forma canónica sale cara guarda copias repetidas, que solo cuestan tiempo.
   - Para cada valor $v$ nuevo de las tablas, los 4-uniformes y las filas $r=3$, da 0 sistemas con $\ge v+1$ aristas.
   - El caso $f_4(12;8,5)\le21$ tardó 7\,553 s: en el nivel 11 guarda 25\,691 sistemas con $\ge15$ aristas (con repeticiones; A da 25\,574 clases) y ninguno se extiende a 22 aristas en $n=12$.
   - El segundo programa comprueba, recorriendo todos los $k$-conjuntos, los 76 sistemas de `datos/`, entre ellos todas las listas de extremales y el testigo de rolottr para $f_4(12;8,5)\ge21$: ningún fallo.

## 6. Qué queda abierto

Todo lo asintótico. En lo finito: $f_3(16;6,4)$ (rolottr: $\ge39$), $f_3(16;7,5)$, $f_3(16;8,6)$, $f_3(16;9,7)$, $f_3(14;10,8)$; para $r=4$, $f_4(13;6,3)$, $f_4(13;7,3)$, $f_4(12;7,4)$, $f_4(15;8,3)$, $f_4(14;8,4)$, $f_4(13;8,5)$; el número de extremales de $f_4(12;8,5)$. Observación sin demostrar (c): $f_4(n;7,4)=\binom{n-4}2$ para $7\le n\le11$.

## 7. Reproducir

```
# en codigo/; A necesita las fuentes de nauty 2.8.9 copiadas en el mismo directorio
cc -O3 -w -o gen1157 gen1157.c nauty.c nautil.c naugraph.c schreier.c naurng.c
cc -O3 -o second1157 second1157.c          # B
cc -O3 -o brute1157 brute1157.c            # C
./gen1157 4 8 5 12 22       # r k s N M : última línea "n=12 >=22: 0 classes"
./second1157 4 8 5 12 22    # mismos recuentos en cada nivel
./gen1157 4 6 3 12 48       # lista con máximo 48: 1 clase
PRINTALL=1 ./gen1157 4 6 3 11 32   # imprime las 33 extremales
python3 -I check_all_extremal.py ../datos/extremales   # 0 fallos
python3 -I sanity.py                                    # cotas de promedio
./compare.sh "4 6 3 11 32" "4 8 5 11 16"   # corre A y B y compara todos los niveles
```

`datos/valores.md` lista, para cada valor, las órdenes exactas (con $M=v$ y $M=v+1$) y los registros.

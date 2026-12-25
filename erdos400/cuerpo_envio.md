# Erdős #400: $g_3(n)$ exacto para todo $n\le10^6$ (OEIS A400981 ampliada de $10^4$ a $10^6$) y $g_3(2^m)$ exacto para $m\le32$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos400 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si $\sum_{n\le x}g_3(n)\sim c_3\,x\log x$ ni el comportamiento para casi todo $n$. Amplía 100 veces la tabla publicada de $g_3$ (OEIS, hasta $10^4$).

## 1. Enunciado y notación

Para $k\ge2$, $g_k(n)$ es el máximo de $(a_1+\dots+a_k)-n$ sobre enteros positivos con $a_1!\cdots a_k!\mid n!$. Erdős y Graham preguntan si $\sum_{n\le x}g_k(n)\sim c_k\,x\log x$ y si $g_k(n)=c_k\log x+o(\log x)$ para casi todo $n<x$. Aquí $k=3$:
$$g_3(n)=\max\{a+b+c-n:\ a,b,c\ge1,\ a!\,b!\,c!\mid n!\}.$$
Es OEIS A400981 (con $g_3(0)=3$); sus sumas parciales $\sum_{j\le n}g_3(j)$ son A400982. Escribo $s_p(m)$ para la suma de cifras de $m$ en base $p$ y $v_p$ para la valoración $p$-ádica. Para $t\ge1$ pongo $S=n+t$ y $Q_t=(n+1)(n+2)\cdots(n+t)$.

## 2. Qué se sabía (búsqueda del 25-12-2026, 11:40–12:30 CET)

- **OEIS A400981 y A400982**: b-files de Seiichi Manyama para $0\le n\le10^4$. Con ellos, $\sum_{n\le10^4}g_3(n)=185\,971$.
- **D. Balsa** (repositorio `davidbp87-droid/erdos-400-g3-table-6000`, 24-12-2026): tabla de $g_3(n)$ con testigos para $n\le6000$ (máximo 24, en $n=4385$). Está en este sitio como envío `xf1n1y` (VERIFIED el 25-12-2026), que vi después de escribir esto; lo nuevo de este envío empieza por encima de $10^4$.
- **$k=2$**: A400979 hasta $10^4$; rolottr (`erdos-400-factorial-excess-1e6`, 25-12-2026) y DerDaehne (`claude-hobby/erdos`) hasta $10^6$. DerDaehne apunta «$g_3$ hasta $10^7$» como tarea pendiente, sin datos.
- **Teoría** (no la uso en las pruebas): Li (arXiv:2606.23661) prueba $g_k(n)\le(k-1)\log_2n+\log_2\log n+O_k(1)$ para todo $n$ y $g_k(n)\ge(3(k-1)/\ln12-\varepsilon)\ln n$ para casi todo $n$ (para $k=3$, el coeficiente $6/\ln12=2{,}4146\ldots$). J. Branch (`oakplank/mathematics`, nota *three-factor-limsup*, 29-11-2026) prueba $1{,}8963\ldots\le\limsup g_3(n)/\log_2n\le2$ (la cota superior es de Li). Branch reduce también la divisibilidad al multinomio, como el lema 1 de abajo.
- **Envíos de este sitio sobre #400** (ft2mzc, wnjcky, bmdz52, w5ku3p; filas de MathMining iguales): tratan $k=2$ y $k$ creciente; ninguno tabula $g_3$.
- **No encontré** ningún valor de $g_3(n)$ con $n>10^4$. Busqué en GitHub (repositorios «erdos 400», «erdos 400 g3», «factorial excess erdos»; código «A400981», «A400981 erdos» y la suma $32\,259\,981$), en los repositorios recientes de rolottr, Balsa, backlands420 y DerDaehne, en OEIS (texto «r!*s!*t! divides n!» y la sucesión de récords $1,4,9,10,21,28,36,64,81,\dots$, que no está), en la wiki de plasma-ai/erdos (E0400 sin datos de $g_3$), en el repositorio de verificación del sitio (`pw/erdosproblemaday-verification`, solo el paquete de Branch para $k=2$) y en los envíos del sitio.

**Lo nuevo es** (i) el valor exacto de $g_3(n)$ para los $990\,000$ enteros $10^4<n\le10^6$, con un testigo $(a,b,c)$ para cada uno, y por tanto A400981 y A400982 hasta $10^6$; (ii) las primeras apariciones de los valores $27$ a $37$ y el máximo $37$ en $[1,10^6]$; (iii) el máximo exacto de $g_3(n)/\ln n$ en $[2,10^6]$, que da $g_3(n)<2\log_2n+1$ en todo ese intervalo; (iv) $g_3(2^m)$ exacto para $20\le m\le32$. **No es nuevo**: $g_3(n)$ para $n\le10^4$ (OEIS, Manyama) y para $n\le6000$ (Balsa), que solo reproduzco como control; el criterio del multinomio (Legendre y Kummer; también en la nota de Branch); las cotas asintóticas de Li y de Branch.

## 3. Resultados

### Resultado 1 (d): tabla exacta para $0\le n\le10^6$

La tabla completa, con un testigo por línea, está en `datos/g3_A_0_1e6.txt.gz` (formato `n g a b c`, con $a\ge b\ge c\ge1$, $a+b+c=n+g$). El SHA-256 de las líneas `n g` para $n=0,\dots,10^6$ es `3b9e7413676b402104157ff8d716e7deeb492683675cfaf1de1a559967893435`. Marco con * lo que no era público.

| $x$ | $g_3(x)$ | $\sum_{n\le x}g_3(n)$ | $\frac{\sum}{x\ln x}$ | media en $(x/2,x]$ | media$/\ln x$ | desv. típica | $\max_{n\le x}g_3$ |
|---|---|---|---|---|---|---|---|
| $10^3$ | 15 | 12 066 | 1,746732 | 14,1160 | 2,0435 | 1,3321 | 17 |
| $10^4$ | 25 | 185 971 | 2,019154 | 20,6546 | 2,2425 | 1,8689 | 26 |
| $10^5$ | 29* | 2 542 027* | 2,207977 | 27,5923 | 2,3966 | 1,8996 | 31* |
| $2\cdot10^5$ | 33* | 5 522 775* | 2,262306 | 29,8075 | 2,4420 | 1,8862 | 33* |
| $5\cdot10^5$ | 34* | 15 144 354* | 2,308175 | 32,3309 | 2,4638 | 1,7785 | 37* |
| $10^6$ | 37* | 32 259 981* | 2,335055 | 34,2313 | 2,4777 | 1,8781 | 37* |

### Resultado 2 (d): primeras apariciones y récords

Menor $n\ge1$ con $g_3(n)=k$, para los valores nuevos ($k\le26$ ya se deducía del b-file):

| $k$ | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| menor $n$ | 13 856 | 16 384 | 20 736 | 65 537 | 65 536 | 131 073 | 131 072 | 262 147 | 262 146 | 262 144 | 262 152 |

Los récords ($g_3(n)>g_3(m)$ para todo $1\le m<n$) por encima de $10^4$ son $(13856,27)$, $(16384,28)$, $(20736,29)$, $(65536,31)$, $(131072,33)$, $(262144,36)$ y $(262152,37)$. El máximo de $g_3$ en $[1,10^6]$ es $37$; se alcanza por primera vez en $n=262\,152=2^{18}+8$, con testigo $108863!\cdot95983!\cdot57343!\mid262152!$, y después en muchos otros $n$ ($48\,629$ solo en $(5\cdot10^5,10^6]$). En $(5\cdot10^5,10^6]$ el mínimo es $20$ y los valores se concentran entre $32$ y $37$ (reparto completo en `datos/stats_1e6.txt`).

### Resultado 3 (d): el mayor cociente $g_3(n)/\ln n$ hasta $10^6$

$$\max_{2\le n\le10^6}\frac{g_3(n)}{\ln n}=\frac{37}{\ln 262152}=2{,}965533\ldots,$$
alcanzado solo en $n=262\,152$ (los siguientes son $2{,}96519$ en $262\,528$ y $2{,}96518$ en $262\,536$, también con $g_3=37$). Equivalentemente, el máximo de $g_3(n)-2\log_2n$ en $[2,10^6]$ es $37-2\log_2262152=0{,}99991\ldots$, en el mismo punto; luego $g_3(n)<2\log_2n+1$ para todo $2\le n\le10^6$.

### Resultado 4 (d): potencias de 2

$g_3(2^m)$ exacto para $1\le m\le32$ (para $m\le19$ son entradas de la tabla):

| $m$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $g_3(2^m)$ | 2 | 3 | 3 | 5 | 6 | 9 | 10 | 14 | 15 | 17 | 19 | 21 | 25 | 28 | 26 | 31 |
| $g_3-2m$ | 0 | −1 | −3 | −3 | −4 | −3 | −4 | −2 | −3 | −3 | −3 | −3 | −1 | 0 | −4 | −1 |

| $m$ | 17 | 18 | 19 | 20* | 21* | 22* | 23* | 24* | 25* | 26* | 27* | 28* | 29* | 30* | 31* | 32* |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $g_3(2^m)$ | 33 | 36 | 37 | 41 | 43 | 45 | 45 | 49 | 51 | 53 | 55 | 57 | 61 | 61 | 61 | 63 |
| $g_3-2m$ | −1 | 0 | −1 | 1 | 1 | 1 | −1 | 1 | 1 | 1 | 1 | 1 | 3 | 1 | −1 | −1 |

Así $g_3(2^m)\ge2m-1$ para $16\le m\le32$, y $g_3(2^{29})=61$ (testigo $214660607!\cdot200589119!\cdot121621247!\mid(2^{29})!$). Los testigos de todos los $m\ge20$ están en `datos/potencias_de_2.txt`.

**Observación (c).** En unidades de $\log_2$, el intervalo abierto de Branch es $[1{,}896;\,2]$ para $\limsup g_3(n)/\log_2n$. Los datos dan $g_3(2^{29})/29=2{,}103$ y $g_3(2^m)\ge2m-1$ en todo $16\le m\le32$, compatibles con que la cota $2$ de Li sea la buena; esto no prueba nada sobre el límite superior. La media en $(x/2,x]$ dividida por $\ln x$ vale $2{,}478$ en $x=10^6$, ya por encima del coeficiente $6/\ln12=2{,}4146$ que Li prueba para casi todo $n$, mientras que $\sum_{n\le x}g_3(n)/(x\ln x)$ sigue creciendo despacio ($2{,}335$ en $10^6$). Los datos no deciden si existe $c_3$.

## 4. Lemas (a) y sus pruebas

**Lema 1 (criterio del multinomio).** Sean $n\ge0$, $t\ge1$ y $a,b,c\ge0$ con $a+b+c=S=n+t$. Entonces $a!b!c!\mid n!$ si y solo si, para todo primo $p\mid Q_t$,
$$s_p(a)+s_p(b)+s_p(c)\ \ge\ s_p(n)+t,$$
o, lo que es lo mismo, $v_p(a!)+v_p(b!)+v_p(c!)\le v_p(n!)$. Para $p=2$, el miembro izquierdo menos $s_2(S)$ es el número de acarreos al sumar $a+b+c$ en binario.

*Prueba.* $M=S!/(a!b!c!)$ es un entero (multinomial) y $M=n!\,Q_t/(a!b!c!)$, así que $n!/(a!b!c!)=M/Q_t$. Por tanto $a!b!c!\mid n!$ si y solo si $v_p(M)\ge v_p(Q_t)$ para todo primo $p$. Si $p\nmid Q_t$ esto se cumple porque $v_p(M)\ge0$. Por Legendre, $v_p(m!)=(m-s_p(m))/(p-1)$, luego $v_p(M)=(s_p(a)+s_p(b)+s_p(c)-s_p(S))/(p-1)$ y $v_p(Q_t)=v_p(S!)-v_p(n!)=(t-s_p(S)+s_p(n))/(p-1)$. La desigualdad $v_p(M)\ge v_p(Q_t)$ es la del enunciado. Lo de los acarreos: si $x_i,y_i,z_i$ son los bits de $a,b,c$, $s_i$ los de $S$ y $c_i\in\{0,1,2\}$ el acarreo que entra en el bit $i$ ($c_0=0$, y no sale acarreo del bit más alto), entonces $x_i+y_i+z_i+c_i=s_i+2c_{i+1}$; sumando en $i$, $s_2(a)+s_2(b)+s_2(c)-s_2(S)=\sum_ic_i$. $\square$

**Lema 2 (monotonía).** (i) Para $n\ge1$, existe una terna válida con suma $n+t$ exactamente para $2\le t\le g_3(n)$. (ii) $g_3(n)\ge g_3(n-1)-1$.

*Prueba.* (i) $(n,1,1)$ vale para $t=2$. Si $(a,b,c)$ vale con suma $n+t$ y $t\ge3$, la mayor de las tres es $\ge2$; al restarle $1$ se sigue dividiendo $n!$ (pues $(a-1)!\mid a!$) y la suma baja en $1$. (ii) Un testigo de $n-1$ divide a $(n-1)!$, que divide a $n!$, y su exceso sobre $n$ es una unidad menor. $\square$

Por el lema 2, para cada $n$ basta probar las sumas $t=\ell+1,\ell+2,\dots$, con $\ell=\max(2,g_3(n-1)-1)$, hasta el primer $t$ sin terna: $g_3(n)$ es el anterior. La única búsqueda que tiene que ser exhaustiva es la del último $t$.

**Lema 3 (la búsqueda no se salta ternas).** Fijados $n,t$, el programa A recorre los bits de $S$ de arriba abajo y elige en cada bit $(x_i,y_i,z_i,c_i)$ compatibles con el acarreo $c_{i+1}$ que pide el bit superior. Cada terna con $a\ge b\ge c$ y $a+b+c=S$ es exactamente una de estas sucesiones. Una rama solo se descarta si: (1) viola $a\ge b\ge c$ en los bits ya fijados (si $a$ y $b$ coinciden en todos los bits superiores, hace falta $x_i\ge y_i$); (2) los acarreos ya contados más $F(i,c_i)$ no llegan a $v_2(Q_t)$, donde $F(i,c)$ es el máximo de $c_1+\dots+c_{i-1}$ sobre **todas** las elecciones de los bits inferiores compatibles con el acarreo $c$ hacia el bit $i$ (se calcula exactamente por recurrencia sobre los bits de $S$ y es una cota superior porque ignora el orden); o (3) para $p\in\{3,5\}$, la suma, sobre las tres variables, del máximo de $s_p$ en el bloque de enteros que comparten los bits ya fijados es menor que $s_p(n)+t$. Por el lema 1, ninguna rama descartada contiene una terna válida. En cada hoja se comprueba la condición del lema 1 para todos los primos $p\mid Q_t$. $\square$

## 5. Método y comprobaciones

- **A** (`g3a.c`): el algoritmo del lema 3, con sumas de cifras precalculadas, criba de menor factor primo para factorizar $Q_t$ y el testigo heredado de $n-1$ por el lema 2. 42 s de CPU hasta $10^6$ (en una máquina cargada).
- **D** (`g3d.c`, escrito por separado): mismo esquema de bits, pero con la condición en forma de Legendre ($v_2(Q_t)=v_2(S!)-v_2(n!)$ y $\sum_kv_p(x!)$ en las hojas), primos de $Q_t$ por división por tentativa, cotas de $s_3$ y $s_5$ calculadas al vuelo (función de máximo de cifras en un intervalo, probada contra fuerza bruta en 300 000 intervalos) y **sin** heredar testigos: en cada $n$ busca de nuevo una terna para $\ell$. 917 s de CPU hasta $10^6$.
- **B** (`g3b.c`): bits de abajo arriba sobre ternas ordenadas cualesquiera, solo poda 2-ádica, orden y Legendre en las hojas. Hasta $10^5$.
- **C** (`g3c.c`): la búsqueda va **en base 3** (acarreos ternarios contra $v_3(Q_t)$, poda 2-ádica con el máximo de $s_2$ en bloques ternarios) y Legendre en las hojas. Hasta $10^5$.
- **Fuerza bruta** (`brute.py`): la definición literal con factoriales exactos y restos, para $n\le250$.
- **Potencias de 2**: `g3single.c` (A para un solo $n$, $m\le26$), `g3a64.c` (A en 64 bits con cotas al vuelo; $n=262152$, $m=20$ y $25\le m\le32$) y `g3dsingle.c` (D para un solo $n$, $18\le m\le32$). Cada caso tarda de décimas a 49 s.

Comprobaciones (salidas en `datos/comprobaciones.txt`):
1. A y D dan el mismo $g_3(n)$ para todo $0\le n\le10^6$ (mismo SHA-256 de las líneas `n g`).
2. A, D, B y C reproducen el b-file de A400981 en todo $0\le n\le10^4$, y $\sum_{n\le10^4}g_3(n)=185\,971$ coincide con A400982.
3. B y C coinciden con A en todo $0\le n\le10^5$.
4. La fuerza bruta literal coincide con A en $0\le n\le250$.
5. La tabla de Balsa coincide con A en sus $6000$ valores.
6. `verify_witness.c` comprueba las $1\,000\,001$ líneas de A y las de D: suma correcta, orden, $g_3(n)\ge g_3(n-1)-1$ y $a!b!c!\mid n!$ primo a primo por Legendre (todos los $p\le\sqrt{n+g}$ y los primos mayores que dividen a $Q_t$, los únicos mayores que pueden fallar, como se explica en el fichero). Cero fallos. Controles negativos: dos copias con un testigo alterado se rechazan.
7. Para $20\le m\le26$ coinciden A y D; para $m=20$ y $25\le m\le32$ coinciden A64 y D. Los testigos de las potencias se comprueban con `verify_lines.py`, sin fallos.
8. La primera versión de A (`g3a_v1.c`, sin la tabla $F$ ni la cota en base 5) da exactamente las mismas líneas hasta $10^5$: esas podas no cambian el resultado. La función de máximo de cifras en un intervalo coincide con la fuerza bruta en 300 000 intervalos aleatorios ($p=3,5$; `tmaxsd.c`).

9. **Comprobación independiente** (Claude Opus 5.5, programa propio escrito sin leer A, B, C ni D; `codigo/comprobacion_independiente.c`, salida en `datos/comprobacion_independiente.txt`). Para cada $n\le10^6$:
   - comprueba el testigo de A: la suma, y $v_p(a!)+v_p(b!)+v_p(c!)\le v_p(n!)$ para cada primo que divide a $(n+1)\cdots(n+g)$;
   - repite la búsqueda exhaustiva con su propio árbol: bits de arriba abajo con el acarreo que exige el primo 2, $a\ge b\ge c$ y los demás primos en las hojas.

   Encuentra solución con $T=g_3(n)$ y ninguna con $T=g_3(n)+1$ en los $1\,000\,001$ valores, con 0 fallos, y la suma de los valores es $32\,259\,981$, como en A. Además:
   - mi propia fuerza bruta literal coincide para $n\le120$;
   - el b-file de OEIS hasta $10^4$ da 0 diferencias;
   - recalculé el SHA-256, las primeras apariciones, los récords y el máximo de $g_3(n)/\ln n$, con los mismos valores.

   Potencias de 2 con $20\le m\le32$: solo comprobé los 13 testigos, en C y por separado en Python. Sus cotas superiores descansan en A64 y D, no en mi programa, porque con solo el primo 2 para podar el árbol crece como $3^m$.

Límite honesto: los cuatro programas de búsqueda los escribí yo en la misma sesión, y A, B y D usan la misma idea de búsqueda por bits; C es el único con otra base. La independencia real la dan el b-file de OEIS y la tabla de Balsa (hasta $10^4$ y $6000$) y la fuerza bruta (hasta $250$). Para todo $n\le10^6$ la da también la comprobación 9, escrita por otro modelo; para $2^m$ con $m\ge20$, las cotas superiores siguen dependiendo solo de A64 y D.

## 6. Qué queda abierto

Las dos preguntas de Erdős y Graham para $k=3$: si existe $c_3$ con $\sum_{n\le x}g_3(n)\sim c_3x\log x$, y si $g_3(n)=c_3\log x+o(\log x)$ para casi todo $n$. También el valor de $\limsup g_3(n)/\log_2n\in[1{,}896;\,2]$. Este envío solo aporta datos exactos.

## 7. Reproducir

```
cc -O3 -march=native -o g3a g3a.c && ./g3a 1000000 A.txt
cc -O3 -march=native -o g3d g3d.c && ./g3d 1000000 D.txt
cmp <(awk '{print $1,$2}' A.txt) <(awk '{print $1,$2}' D.txt)
cc -O3 -o g3b g3b.c && ./g3b 100000 B.txt
cc -O3 -o g3c g3c.c && ./g3c 100000 C.txt
python3 brute.py 250 > brute.txt
cc -O2 -o verify_witness verify_witness.c && ./verify_witness A.txt
python3 stats.py A.txt
cc -O3 -o g3a64 g3a64.c && ./g3a64 536870912 4294967296
cc -O3 -o g3dsingle g3dsingle.c && ./g3dsingle 536870912 4294967296
```

El núcleo de la búsqueda de A (`g3a.c`, función `rec`: bit $i$, acarreo `co` que pide el bit $i+1$, acarreos contados `acc`; `M3`, `M5` son los máximos de $s_3$, $s_5$ en cada bloque diádico):

```c
  for(int m=7;m>=0;m--){
    int x=(m>>2)&1, y=(m>>1)&1, z=m&1;
    if(abeq && x<y) continue;
    if(bceq && y<z) continue;
    int ci = si + 2*co - (x+y+z);
    if(ci<0 || ci>2) continue;
    if(i==0 && ci!=0) continue;
    int acc2 = acc + ci;
    if(i>0){ if(F2[i][ci] < 0 || acc2 + F2[i][ci] < need2) continue; }
    uint32_t A2=A|((uint32_t)x<<i), B2=B|((uint32_t)y<<i), C2=C|((uint32_t)z<<i);
    if(i==0){
      if(acc2 < need2) continue;
      if(leafcheck(A2,B2,C2)) return 1;
      continue;
    }
    if(need3s){
      int u = M3[i][A2>>i] + M3[i][B2>>i] + M3[i][C2>>i];
      if(u < need3s) continue;
    }
    if(need5s){
      int u = M5[i][A2>>i] + M5[i][B2>>i] + M5[i][C2>>i];
      if(u < need5s) continue;
    }
    if(rec(i-1, ci, acc2, abeq && x==y, bceq && y==z, A2, B2, C2)) return 1;
  }
```

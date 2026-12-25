# Erdős #913: censo exacto hasta $10^{18}$ de los $n$ con todos los exponentes de $n(n+1)$ distintos

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos913 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional. **No** decide si hay infinitos $n$. Amplía a $10^{18}$ los censos exactos publicados: hasta $10^{12}$ (envío gaa9jo, VERIFIED) y hasta $10^{16}$ (repositorio público de rolottr, 24-12-2026).

## 1. Enunciado y notación

Escribimos $n(n+1)=\prod_i p_i^{k_i}$ con primos distintos. $n$ es *solución* si los $k_i$ son distintos dos a dos. Definimos
$$C(X)=\#\{1\le n\le X:\ n \text{ es solución}\}.$$
Las soluciones forman la sucesión OEIS A359747. Erdős pregunta si hay infinitas.

El conjunto de Formal Conjectures (`913.lean`) contiene además $n=0$, porque $0$ no tiene factores primos y la condición se cumple trivialmente. Aquí contamos desde $n\ge1$.

$\omega(n(n+1))$ es el número de primos distintos de $n(n+1)$. Un número es *potente* si todos sus exponentes son $\ge2$; el 1 es potente.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío `v78rxe` de este sitio** (Aleznox, 24-12-2026, VERIFIED el 25-12-2026; revisado después de escribir esto): $C(10^{12})=46\,992$, el mismo valor que gaa9jo. Mis valores coinciden; lo nuevo de este envío empieza por encima de $10^{16}$.
- **Envío `zfxxc6` de este sitio** (N. F. Martini, 24-12-2026, VERIFIED el 25-12-2026; revisado después de escribir esto): es el censo de rolottr hasta $10^{16}$ citado abajo, con $C(10^{16})=2\,099\,547$. Mis valores coinciden; lo nuevo de este envío empieza por encima de $10^{16}$.
- **Informe del sitio** (/report/913, 28-07-2026):
  - $C(10^8)=1469$, con el reparto por $\omega$;
  - una cota elemental $O(\sqrt X)$ para los candidatos;
  - la clasificación completa del caso $\omega=2$: es su Proposición 3.2, que usa el teorema de Mihăilescu.
- **Envío gaa9jo** (D. Balsa, 23-12-2026, VERIFIED): $C(10^{12})=46\,992$. La última solución es 999 760 216 968, y el SHA-256 de la lista es `c5cb1f17…9fbc5`.
- **Repositorio `rolottr/erdos-913-distinct-exponents-1e16`** (GitHub, un único commit del 24-12-2026):
  - $C(10^{13}),\dots,C(10^{16})$, con $C(10^{16})=2\,099\,547$;
  - el reparto por $\omega$ y las dos primeras soluciones con $\omega=7$;
  - el mayor hueco hasta $10^{16}$ y un resumen FNV-1a-64 de la lista.

  No figura entre los envíos publicados del sitio.
- **OEIS A359747:** un b-file de 1000 términos (A. Eldar), hasta 32 327 407.
- Si hubiera infinitos primos $p$ con $8p^2-1$ primo, la respuesta sería afirmativa ($n=8p^2-1$, con exponentes $\{1,2,3\}$). `913.lean` recoge esta implicación como probada; la hipótesis sigue abierta.

Estas son las fuentes donde busqué:
- las páginas /problem/913 y /report/913 y la lista de envíos del sitio; el único envío sobre #913 es gaa9jo;
- los datos de MathMining, donde #913 solo tiene gaa9jo;
- la wiki de plasma-ai/erdos: E0913 figura abierto y sin reclamaciones;
- GitHub, búsqueda de repositorios «erdos 913» y «A359747»: aparecen Balsa, rolottr y una plantilla de vibemathing. La búsqueda de código quedó en parte limitada por el límite de peticiones;
- las notas de `techno-optimist/erdos-frontier-atlas`, `przchojecki/agentic-erdos` (hasta $5\cdot10^7$) y `rjwalters/lean-genius`.

**No encontré** ningún valor por encima de $10^{16}$.

**Lo nuevo es** el censo exacto para $X=10^{17}$ y $X=10^{18}$: $C(X)$, la última solución, el reparto por $\omega$ y los 181 $n$ con $\omega=7$ hasta $10^{18}$. **Ya era público**, y aquí solo lo reproduzco como control: $C(X)$ hasta $10^{12}$ (gaa9jo; también Aleznox/erdos-913 hasta $10^{12}$) y hasta $10^{16}$ con su reparto por $\omega$ (rolottr), la clasificación del caso $\omega=2$ y la cota $O(\sqrt X)$ del informe.

## 3. Resultados

**Resultado (d).** Censo exacto de las soluciones $1\le n\le X$ para $X=10^{13},\dots,10^{18}$. Las filas $10^{13}$ a $10^{16}$ coinciden en todo con rolottr; las filas $10^{17}$ y $10^{18}$ son nuevas.

| $X$ | $C(X)$ | última solución $\le X$ | $\omega=3$ | $\omega=4$ | $\omega=5$ | $\omega=6$ | $\omega=7$ |
|---|---|---|---|---|---|---|---|
| $10^{13}$ | 118 481 | 9 999 593 856 000 | 34 903 | 63 485 | 19 805 | 274 | 0 |
| $10^{14}$ | 303 608 | 99 999 906 750 000 | 91 546 | 158 749 | 52 035 | 1 264 | 0 |
| $10^{15}$ | 791 794 | 999 996 621 304 327 | 244 337 | 407 925 | 134 589 | 4 929 | 0 |
| $10^{16}$ | 2 099 547 | 9 999 996 006 641 791 | 662 567 | 1 073 013 | 347 172 | 16 779 | 2 |
| $10^{17}$ | **5 641 094** | **99 999 978 757 374 151** | 1 818 981 | 2 867 954 | 902 001 | 52 122 | **22** |
| $10^{18}$ | **15 345 770** | **999 999 797 554 778 431** | 5 046 019 | 7 781 493 | 2 365 744 | 152 319 | **181** |

En todas las filas hay exactamente una solución con $\omega=1$ ($n=1$) y 13 con $\omega=2$. No hay ninguna con $\omega\ge8$ hasta $10^{18}$.

Más datos:
- **SHA-256** de la lista completa ($n\le10^{18}$, un $n$ por línea, en orden creciente, con salto de línea tras cada uno): `ace95bf4508a666875a16f6ec5362a280d8f0ce3a0aa769fdedd40305bfeaaed`. El de la lista hasta $10^{17}$ es `152b457015e7b8211f649a262a801d24806cbcc18af6e0eae590d3bd35598892`.
- **Mayor hueco** entre soluciones consecutivas:
  - hasta $10^{17}$: 476 031 714 736, entre 92 582 407 687 500 000 y 92 582 883 719 214 736;
  - hasta $10^{18}$: 2 027 418 818 335, entre 919 513 174 984 950 016 y 919 515 202 403 768 351.

  Hasta $10^{16}$ obtengo el mismo hueco que rolottr: 118 144 382 664.
- **Testigos**, factorizados de nuevo con un programa aparte (`fac.py`):
  - 99 999 978 757 374 151 es primo y $n+1=2^3\cdot111\,803\,387^2$;
  - 999 999 797 554 778 431 es primo y $n+1=2^6\cdot1013^3\cdot3877^2$;
  - $919\,513\,174\,984\,950\,016=2^8\cdot59\,932\,031^2$ y $n+1$ es primo;
  - 919 515 202 403 768 351 es primo y $n+1=2^5\cdot3^4\cdot18\,834\,841^2$.
- **Los 181 $n$ con $\omega=7$** están en `datos/omega7_hasta_1e18.txt`, con su factorización.

## 4. Lemas que hacen exacto el cálculo

**Lema 1 (a).** Si $n$ es solución, uno de $n$ y $n+1$ es potente con exponentes distintos dos a dos.
*Prueba.* Como $\gcd(n,n+1)=1$, los exponentes de $n(n+1)$ son los de $n$ junto con los de $n+1$. Dos primos con exponente 1 repetirían el 1, así que a lo sumo uno tiene exponente 1. Luego uno de los dos factores no tiene ninguno y es potente. Sus exponentes son parte de los de $n(n+1)$, así que son distintos. $\square$

**Lema 2 (a).** Sea $m$ potente con exponentes distintos. Entonces $m=A^2s$ de forma única, donde:
- $s$ tiene todos sus exponentes $\ge3$ y distintos ($s=1$ vale);
- $A=1$ o $A$ es un primo que no divide a $s$.

Y todo número de esa forma es potente con exponentes distintos.
*Prueba.* A lo sumo un primo de $m$ tiene exponente 2 y $A$ es ese primo (o 1 si no hay). La recíproca es inmediata. $\square$

Los candidatos son, pues, los $m=A^2s\le X+1$, con $s\le X+1$ y $A\le\sqrt{(X+1)/s}$. Para cada uno se estudia el vecino $N=m+1$ (si $m\le X$, con $n=m$) y el vecino $N=m-1$ (si $m\ge2$, con $n=m-1$). Por el lema 1, toda solución aparece. Una solución $n$ con $n$ y $n+1$ potentes aparece dos veces; después de ordenar, el único caso es $n=8$.

**Lema 3 (a), la prueba del vecino en el programa A.** Sea $E$ el conjunto de exponentes de $m$. El programa:
1. divide $N$ por los primos $p$ en orden creciente mientras $p^4\le R$ si $2\in E$, o mientras $p^3\le R$ si $2\notin E$. Aquí $R$ es el cofactor que queda;
2. comprueba cada potencia exacta $p^e\Vert N$ contra los exponentes ya usados;
3. al parar, todo primo de $R$ es $\ge p$ y $p^4>R$ (o $p^3>R$). Por tanto $R$ tiene a lo sumo 3 (o 2) factores primos contando multiplicidad.

El caso $R=1$ es válido. Si $R=q$, $q^2$ o $q^3$ con $q$ primo, se añade el exponente 1, 2 o 3. En otro caso, $R$ es $q_1q_2$, $q_1q_2^2$ o $q_1q_2q_3$. Esas formas repiten el exponente 1 o usan el 2, y el 2 ya está en $E$ cuando $\Omega(R)$ puede ser 3; con $\Omega(R)\le2$ solo cabe $q_1q_2$. Así que se rechaza. $\square$

**Primalidad (b).** A usa Miller–Rabin con los primeros $k$ primos como bases y con los umbrales publicados. Para $R<\psi_9=3\,825\,123\,056\,546\,413\,051$ (Jiang y Deng, 2014) bastan las bases $2,\dots,23$, y aquí siempre $R\le N\le10^{18}+2$.

El programa B factoriza $N$ por completo:
- usa Pollard–Brent solo para *proponer* divisores;
- decide la primalidad con Miller–Rabin determinista para $N<2^{64}$, con las 7 bases de Sinclair, cuya validez se apoya en la lista de pseudoprimos de base 2 de Feitsma;
- cada primo se divide por completo, así que cada exponente es exacto.

## 5. Método y comprobaciones

- **A** (`a913.c`, C, 2 hilos):
  - 1 227 115 valores de $s$ y los 50 847 534 primos $A\le10^9$;
  - 536 173 435 pruebas de vecino y 15 345 771 aciertos, con 1 repetido ($n=8$);
  - 216 s de reloj y 0,76 GB.
- **B** (`b913.c` y `nt64.h`, C, 2 hilos), escrito en otra sesión de Claude a partir solo del enunciado, sin ver A:
  - enumera los mismos candidatos con otro código: 268 086 718 valores de $m$ y 536 173 435 comprobaciones de vecino;
  - factoriza cada vecino por completo, sin la poda del lema 3;
  - 459 s de reloj y 0,3 GB.

Comprobaciones:
1. Las dos listas hasta $10^{18}$ son **idénticas byte a byte**: `cmp` sin diferencias y el mismo SHA-256 `ace95bf4…feaaed`. También coinciden las tablas por décadas de A, de B y de la retabulación independiente de B a partir de su fichero con $\omega$ (`summarize.py`).
2. **Concordancia con lo publicado:**
   - el prefijo $n\le10^{12}$ tiene el SHA-256 de Balsa, `c5cb1f17…`;
   - el prefijo $n\le10^{16}$ da el FNV-1a-64 de rolottr, `1aaba26fdf39e554`, con la misma convención (8 bytes little-endian por término). Con $10^{12}$ da `d2c7ad246fb253c6`, también el suyo;
   - coinciden los recuentos, las últimas soluciones, el reparto por $\omega$ y el mayor hueco;
   - $C(10^8)=1469$ y su reparto por $\omega$ coinciden con el informe del sitio.
3. **Fuerza bruta** (de B): con la definición literal, B obtiene la misma lista hasta $10^9$ (3358 soluciones) mediante factorización completa de todos los enteros, y hasta $10^6$ con una criba.
4. **Python independiente** (`pycheck.py`, de B, con su propia factorización):
   - volvió a verificar todas las soluciones hasta $10^{14}$ y su $\omega$ hasta $10^{13}$;
   - en la ejecución final, 100 000 soluciones al azar de la lista hasta $10^{18}$, y todas las de hasta $10^{13}$ con su $\omega$: 0 fallos;
   - además, una enumeración en Python de **todos** los potentes hasta $10^{11}+1$, sin el filtro del lema 2, dio el mismo conjunto.
5. **Pruebas cruzadas dentro de B:** dio la misma lista en estos casos:
   - con otra ruta de Miller–Rabin y de rho, hasta $10^{16}$;
   - enumerando *todos* los potentes $a^2b^3$ en lugar de usar el lema 2, en $10^{12}$, $10^{14}$, $10^{15}$ y $10^{16}$;
   - con 1, 2 y 3 hilos;
   - partiendo el trabajo en unidades.
6. **Controles negativos** (B): rechaza correctamente $288=2^5 3^2$ (con $289=17^2$) y $9800=2^3 5^2 7^2$ (con $9801=3^4 11^2$). Y cuenta $n=8$ una sola vez.
7. **Control teórico, el caso $\omega=2$.** Por la Proposición 3.2 del informe (b, Mihăilescu), las soluciones con $\omega=2$ son exactamente:
   - $n=8$;
   - $n=2^q-1$ con $2^q-1$ primo;
   - $n=2^{2^j}$ con $2^{2^j}+1$ primo y $j\ge1$.

   Hasta $10^{18}$ eso da $1+8+4=13$, porque los primos de Mersenne $\le10^{18}$ tienen $q\in\{2,3,5,7,13,17,19,31\}$ y $2^{61}-1>10^{18}$, y los de Fermat usados son 5, 17, 257 y 65 537. Ambos programas dan 13.

## 6. Qué queda abierto

Sigue abierto si hay infinitas soluciones. Ningún censo finito lo decide.

Observación (c): la razón $C(10^{k+1})/C(10^k)$ crece despacio. Para $k=12,\dots,17$ vale 2,52; 2,56; 2,61; 2,65; 2,69 y 2,72. El número de soluciones con $\omega=7$ pasa de 2 a 22 y a 181. Es coherente con que haya infinitas soluciones, pero no prueba nada.

La primera solución con $\omega=8$, si existe, es mayor que $10^{18}$. B admite solo $X<2^{60}$, y pasar de $10^{19}$ exigiría aritmética de más de 64 bits en los dos programas.

## 7. Reproducir

```
cc -O3 -march=native -o a913 codigo/A/a913.c -lpthread -lm
./a913 1e18 2 lista_A.txt                    # unos 4 min con 2 hilos; escribe la tabla por décadas
cc -O3 -march=native -o b913 codigo/B/b913.c -lm -lpthread
./b913 1e18 2 lista_B.txt -omegafile omega_B.txt
cmp lista_A.txt lista_B.txt && shasum -a 256 lista_A.txt   # ace95bf4...feaaed
python3 codigo/B/summarize.py omega_B.txt
python3 codigo/B/pycheck.py verifysample lista_B.txt 100000 1
cc -O2 -o fnv codigo/A/fnv.c && ./fnv lista_A.txt 10000000000000000  # 1aaba26fdf39e554
python3 codigo/A/fac.py 999999797554778431                 # factorización de un testigo
sh codigo/B/run_tests.sh                                   # fuerza bruta y pruebas de B
```

En `datos/` están:
- los registros de las dos ejecuciones finales;
- la tabla retabulada y las comprobaciones posteriores;
- la lista hasta $10^{13}$ (118 481 términos) y la lista de los 181 casos con $\omega=7$;
- los SHA-256 de los prefijos hasta $10^{13},\dots,10^{18}$.

La lista completa no se incluye porque ocupa 283 MB. Cualquiera de los dos programas la regenera en unos minutos, y su SHA-256 permite comprobarla.

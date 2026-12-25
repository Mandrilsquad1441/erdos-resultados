# Erdős #932: 527 primos «buenos» explícitos entre $10^{12}$ y $1{,}01\cdot10^{27}$, 276 de ellos por encima de $1{,}01\cdot10^{14}$, al menos uno en cada década, con certificados que se comprueban en segundos

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos932 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (testigos explícitos con certificado). **No** decide si hay infinitos. El censo público completo llega a $10^{12}$, y de unos datos públicos de 2022 se deducen primos buenos hasta $1{,}004\cdot10^{14}$. Aquí se dan primos buenos hasta $1{,}01\cdot10^{27}$.

## 1. Enunciado y notación

Sea $p$ primo, $q$ el primo siguiente y $g=q-p$. Llamo a $p$ **bueno** si hay al menos dos enteros $n$ con $p<n<q$ cuyos factores primos son todos $<g$, es decir, $P^+(n)<g$, donde $P^+(n)$ es el mayor factor primo de $n$. Erdős (#932) pregunta si hay infinitos primos buenos. Son los términos de OEIS A387863 (A387864 da sus índices $r$).

## 2. Qué se sabía (búsqueda del 25-12-2026; última comprobación del sitio y de GitHub a las 19:26 CET; Zenodo e issues de teorth/erdosproblems, a las 19:25 CET)

- **Censo completo hasta $10^{12}$** (backlands420, envío 5c96ef de este sitio, 24-12-2026, veredicto PARTIAL; repositorio `backlands420/erdos-932-census-1e12`): 166 597 primos buenos menores que $10^{12}$, con la lista publicada. El mayor es $999\,954\,656\,971$ (hueco 112).
- A. Menauges (envío 3xqnac, 30-11-2026, PARTIAL): recuentos hasta $10^{11}$, sin código publicado.
- `davidbp87-droid/erdos-932-smooth-prime-gaps-1e9` (GitHub, creado el 25-12-2026 a las 18:05 UTC, no enviado al sitio): censo hasta $10^9$.
- OEIS A387863/A387864 (C. W. Wu): b-files de 10 000 términos (hasta $1{,}1\cdot10^{8}$). El README de backlands420 cita además un censo verificado en Lean hasta $1{,}5\cdot10^8$ (no lo comprobé).
- **Datos de Guralnick, Shareshian y Woodroofe** (Zenodo 5914768, 2022; complemento de un artículo de Math. Comp. sobre generación invariable de grupos alternados). Listan todo $n$ entre 25 y $1{,}01\cdot10^{14}$ (la descripción dice $10^{15}$, pero los 101 archivos llegan a $1{,}01\cdot10^{14}$) cuya mayor potencia de primo $p^a\mid n$ cumple $r+p^a\le n$, con $r$ el mayor primo menor que $n-1$. No mencionan este problema, pero un hueco con dos de esas entradas suele dar un primo bueno, porque $P^+(n)\le p^a$. Lo comprobé en cinco de sus 101 archivos (out-1, out-2, out-10, out-99 y out-100): salen **359 primos buenos entre $1{,}016\cdot10^{12}$ y $100\,421\,890\,781\,903\approx1{,}004\cdot10^{14}$**, verificados con mi verificador desde la definición (`datos/gsw_deducidos.txt`). No todo hueco con dos entradas sirve: en 36 casos las dos entradas no están en el mismo hueco (si $n-1$ es primo, $r$ no es el primo anterior a $n$). Por tanto, la existencia de primos buenos entre $10^{12}$ y $10^{14}$ ya se deducía de datos públicos, aunque nadie lo haya dicho.
- Formal Conjectures (`ErdosProblems/932.lean`): Erdős probó que los $r$ con **al menos un** entero así tienen densidad 0. Según la copia de los comentarios del foro que guarda `przchojecki/agentic-erdos` (`notes/ep932.md`), con un solo entero liso el problema es fácil (huecos alrededor de potencias de 2) y con dos la heurística está al límite.
- El informe del sitio para #932 está marcado SKIPPED.
- **No encontré ningún primo bueno mayor que $1{,}01\cdot10^{14}$, ni publicado ni deducible de datos publicados.** Busqué en la página del problema y sus dos envíos; en GitHub (repositorios «erdos 932» y «erdos-932» ordenados por actualización, código «A387863», issues de teorth/erdosproblems); en la wiki de plasma-ai/erdos (#932 abierto, sin progreso recopilado); en OEIS; en Zenodo; y en arXiv, donde solo aparece un artículo sobre huecos que son números lisos, que es otra pregunta. Una búsqueda no prueba la ausencia.

## 3. Resultados

### Resultado 1 (a): una construcción con tres números lisos en progresión aritmética

**Lema.** Sean $c>a\ge1$ enteros tales que $c-a$, $c$ y $c+a$ tienen todos sus factores primos $\le P$. Sea $(p,q)$ el hueco entre primos consecutivos que contiene a $c^2$. Si $p<c^2-a^2$ y $q-p>P$, entonces $p$ es bueno.

*Prueba.* $n_1=c^2-a^2=(c-a)(c+a)$ y $n_2=c^2$ son dos enteros distintos de $(p,q)$. Sus factores primos están entre los de $c-a$, $c$ y $c+a$, luego son $\le P<q-p$. $\square$

La ventaja es de cálculo: basta buscar ternas lisas cerca de $\sqrt N$, mucho más frecuentes que pares de números lisos cerca de $N$, y después examinar el hueco alrededor de $c^2$. Estos testigos no aparecen en los datos de Guralnick, Shareshian y Woodroofe, porque $n_2=c^2$ suele tener cuadrados de primos mayores que el hueco. De los 87 testigos míos que caen en los rangos de los cinco archivos que comprobé, ninguno coincide con un primo bueno deducido de esos datos.

### Resultado 2 (d, con certificado): 527 primos buenos explícitos

Con esta construcción encontré **527 primos buenos distintos** $p$ con $10^{12}<p<1{,}02\cdot10^{27}$:

- 276 están por encima de $1{,}01\cdot10^{14}$, donde acaban los datos públicos. El menor de ellos es $101\,458\,419\,039\,503$.
- Los otros 251 están entre $10^{12}$ y $1{,}01\cdot10^{14}$.

Hay al menos uno en cada década $[10^k,10^{k+1})$ para $12\le k\le27$. Están todos en `datos/testigos.txt` (con $q$, $g$, $c$, $a$ y los mayores factores primos de $c-a$, $c$ y $c+a$) y en `datos/verificacion.txt` (salida del verificador, con la factorización de cada $n$ admisible).

La tabla da, para cada década, cuántos hallé y el menor de ellos; no afirmo que sea el menor primo bueno de la década. La última columna factoriza los dos $n$ del hueco con $P^+(n)<g$.

| $k$ | hallados | $p$ (el menor hallado en $[10^k,10^{k+1})$) | $g$ | $n_1$; $n_2$ |
|---|---|---|---|---|
| 12 | 153 | $1\,021\,490\,233\,273$ | 126 | $3^{4}\cdot 5\cdot 11\cdot 13\cdot 41\cdot 71\cdot 73\cdot 83$; $2^{20}\cdot 3^{2}\cdot 7^{2}\cdot 47^{2}$ |
| 13 | 98 | $10\,099\,753\,916\,029$ | 252 | $2^{3}\cdot 5\cdot 11\cdot 79\cdot 89\cdot 113\cdot 167\cdot 173$; $3^{2}\cdot 67^{2}\cdot 97^{2}\cdot 163^{2}$ |
| 14 | 39 | $101\,458\,419\,039\,503$ | 240 | $2^{4}\cdot 3\cdot 5^{2}\cdot 7^{2}\cdot 43\cdot 47\cdot 53\cdot 89\cdot 181$; $7^{2}\cdot 29^{6}\cdot 59^{2}$ |
| 15 | 15 | $1\,006\,087\,982\,831\,909$ | 350 | $3\cdot 5^{2}\cdot 11\cdot 13\cdot 19\cdot 29\cdot 71\cdot 79\cdot 127\cdot 239$; $2^{2}\cdot 5^{2}\cdot 7^{2}\cdot 31^{2}\cdot 47^{2}\cdot 311^{2}$ |
| 16 | 44 | $10\,075\,424\,688\,251\,929$ | 340 | $5^{3}\cdot 41\cdot 43\cdot 59\cdot 89\cdot 193\cdot 197\cdot 229$; $3^{8}\cdot 5^{2}\cdot 17^{2}\cdot 61^{2}\cdot 239^{2}$ |
| 17 | 14 | $100\,912\,078\,920\,891\,209$ | 248 | $2^{10}\cdot 7^{2}\cdot 11^{2}\cdot 17\cdot 19\cdot 37\cdot 47\cdot 127\cdot 233$; $2^{6}\cdot 3^{2}\cdot 23^{4}\cdot 131^{2}\cdot 191^{2}$ |
| 18 | 36 | $1\,018\,555\,164\,116\,803\,487$ | 282 | $2^{13}\cdot 3^{3}\cdot 67^{2}\cdot 157\cdot 173\cdot 179\cdot 211$; $2^{4}\cdot 5^{2}\cdot 7^{2}\cdot 23^{2}\cdot 37^{2}\cdot 43^{2}\cdot 197^{2}$ |
| 19 | 5 | $10\,040\,928\,853\,856\,670\,509$ | 284 | $2^{6}\cdot 3\cdot 11\cdot 37\cdot 67\cdot 79\cdot 97\cdot 101\cdot 109\cdot 127\cdot 179$; $2^{6}\cdot 7^{2}\cdot 17^{2}\cdot 89^{2}\cdot 149^{2}\cdot 251^{2}$ |
| 20 | 89 | $100\,784\,551\,375\,241\,562\,893$ | 236 | $2^{3}\cdot 5\cdot 7\cdot 13^{2}\cdot 31\cdot 41\cdot 43\cdot 79\cdot 109\cdot 131\cdot 179\cdot 193$; $3^{2}\cdot 23^{4}\cdot 163^{2}\cdot 197^{4}$ |
| 21 | 16 | $1\,012\,987\,710\,506\,642\,850\,653$ | 420 | $2^{5}\cdot 3^{4}\cdot 5\cdot 13\cdot 83\cdot 101\cdot 167\cdot 193\cdot 211\cdot 263\cdot 401$; $2^{2}\cdot 3^{14}\cdot 109^{2}\cdot 241^{2}\cdot 277^{2}$ |
| 22 | 7 | $10\,586\,051\,918\,289\,403\,654\,771$ | 378 | $2^{3}\cdot 5^{4}\cdot 11^{2}\cdot 23\cdot 29\cdot 101\cdot 103\cdot 137\cdot 193\cdot 283\cdot 337$; $3^{2}\cdot 11^{2}\cdot 19^{2}\cdot 43^{2}\cdot 109^{2}\cdot 157^{2}\cdot 223^{2}$ |
| 23 | 1 | $102\,096\,774\,206\,706\,505\,498\,219$ | 462 | $2^{4}\cdot 5\cdot 13\cdot 17\cdot 23^{2}\cdot 37\cdot 41^{2}\cdot 59\cdot 163\cdot 199\cdot 293\cdot 313$; $2^{14}\cdot 11^{2}\cdot 107^{2}\cdot 113^{2}\cdot 137^{4}$ |
| 24 | 5 | $1\,013\,689\,212\,320\,514\,384\,863\,881$ | 462 | $2^{8}\cdot 3^{4}\cdot 5^{3}\cdot 11\cdot 29^{2}\cdot 37\cdot 83\cdot 293\cdot 313\cdot 367\cdot 409$; $3^{2}\cdot 5^{2}\cdot 19^{2}\cdot 23^{2}\cdot 71^{2}\cdot 89^{2}\cdot 109^{2}\cdot 223^{2}$ |
| 25 | 1 | $10\,491\,631\,410\,704\,166\,065\,716\,367$ | 882 | $3^{3}\cdot 5\cdot 7^{3}\cdot 29\cdot 47\cdot 137\cdot 163\cdot 179\cdot 211\cdot 431\cdot 557\cdot 821$; $2^{4}\cdot 3^{2}\cdot 7^{2}\cdot 19^{2}\cdot 23^{2}\cdot 37^{2}\cdot 59^{2}\cdot 83^{2}\cdot 487^{2}$ |
| 26 | 3 | $104\,705\,293\,221\,080\,914\,711\,024\,763$ | 500 | $2^{5}\cdot 3^{2}\cdot 5^{2}\cdot 17^{2}\cdot 47\cdot 83^{2}\cdot 103\cdot 179\cdot 227\cdot 251\cdot 337\cdot 439$; $2^{2}\cdot 5^{2}\cdot 7^{2}\cdot 29^{2}\cdot 107^{2}\cdot 347^{2}\cdot 349^{2}\cdot 389^{2}$ |
| 27 | 1 | $1\,012\,534\,567\,766\,419\,515\,696\,070\,063$ | 474 | $2^{8}\cdot 5^{2}\cdot 13\cdot 19\cdot 23^{2}\cdot 41\cdot 79\cdot 139\cdot 229\cdot 263\cdot 281\cdot 367\cdot 433$; $2^{4}\cdot 3^{4}\cdot 7^{2}\cdot 17^{2}\cdot 37^{2}\cdot 71^{2}\cdot 97^{2}\cdot 103^{2}\cdot 283^{2}$ |

El mayor es

$$p=1\,012\,534\,567\,766\,419\,515\,696\,070\,063,\qquad q=p+474,$$

con $c=31\,820\,348\,328\,804$ y $a=4$:

- $c-a=2^5\cdot5^2\cdot19\cdot23^2\cdot41\cdot263\cdot367$;
- $c=2^2\cdot3^2\cdot7\cdot17\cdot37\cdot71\cdot97\cdot103\cdot283$;
- $c+a=2^3\cdot13\cdot79\cdot139\cdot229\cdot281\cdot433$.

Los dos enteros del hueco son

- $n_1=c^2-16=2^8\cdot5^2\cdot13\cdot19\cdot23^2\cdot41\cdot79\cdot139\cdot229\cdot263\cdot281\cdot367\cdot433$;
- $n_2=c^2$.

Todos sus factores son $\le433<474$.

De los 527, 522 tienen exactamente dos enteros admisibles y 5 tienen tres. Los huecos van de 68 a 882.

### Resultado 3 (d): control contra el censo público

El mismo programa, con centros $50\le c<10^6$ (luego $p<10^{12}$), encuentra 612 primos buenos distintos. **Los 612 están en la lista de backlands420, con el mismo $g$ y el mismo número de enteros admisibles** (`datos/control_resultado.txt`). La construcción solo alcanza una parte pequeña del censo: 612 de 166 597.

**Lo nuevo es** lo siguiente:

- 276 primos buenos explícitos por encima de $1{,}01\cdot10^{14}$, hasta $1{,}01\cdot10^{27}$, al menos uno en cada década desde $10^{14}$ hasta $10^{27}$.
  - Hasta ahora, el mayor primo bueno publicado que encontré era $999\,954\,656\,971<10^{12}$.
  - El mayor que se podía deducir de datos publicados era $100\,421\,890\,781\,903\approx1{,}004\cdot10^{14}$.
- 251 primos buenos explícitos más entre $10^{12}$ y $1{,}01\cdot10^{14}$, distintos de los que se deducen de los datos de 2022 en los rangos que comprobé.
- La construcción del lema, que los produce.
- Certificados de primalidad para todos los extremos.

No es nuevo:

- la definición;
- el censo hasta $10^{12}$ y sus recuentos;
- las sucesiones de OEIS;
- la existencia de primos buenos entre $10^{12}$ y $10^{14}$, que se deduce de los datos de 2022;
- el criterio de Pocklington y la cota $\psi_{13}$ de Sorenson y Webster.

No doy ningún censo nuevo: por encima de $10^{12}$ no sé cuántos primos buenos hay, ni cuál es el menor.

## 4. Pruebas de primalidad usadas

1. **(b) Miller–Rabin con las 13 primeras bases primas** ($2,3,\dots,41$). Si $n<\psi_{13}=3\,317\,044\,064\,679\,887\,385\,961\,981$ pasa las 13 pruebas fuertes, $n$ es primo (J. Sorenson y J. Webster, *Strong pseudoprimes to twelve prime bases*, Math. Comp. 86 (2017), 985–1003; arXiv:1509.00864). Que una prueba fuerte falle demuestra siempre, para cualquier $n$, que $n$ es compuesto. Así se certifica cada entero interior de cada hueco, o bien con un factor pequeño.
2. **(a) Criterio de Pocklington**, independiente del anterior. Supongamos que $N-1=F\,R$ con $F$ totalmente factorizado y que, para cada primo $\ell\mid F$, hay un $a$ con $a^{N-1}\equiv1\pmod N$ y $\gcd(a^{(N-1)/\ell}-1,N)=1$.
   - Para cada primo $r\mid N$, el orden de $a$ módulo $r$ divide a $N-1$ pero no a $(N-1)/\ell$, así que $\ell^{v_\ell(N-1)}\mid r-1$.
   - Luego $r\equiv1\pmod F$ y $r\ge F+1$.
   - Si $(F+1)^2>N$, $N$ no puede tener dos factores primos, y por tanto es primo.

   Los primos $\ell$ usados se certifican igual, de forma recursiva, hasta $\ell<10^7$, que se comprueba por división.

Los 522 testigos con $p<\psi_{13}$ (hasta $3{,}21\cdot10^{24}$) tienen sus extremos $p,q$ probados por los dos métodos. Los 5 testigos por encima de $\psi_{13}$ (desde $1{,}049\cdot10^{25}$) tienen sus extremos probados solo por Pocklington. El certificado está en `datos/certificados_pocklington.txt`, y el verificador lo comprueba con código propio, distinto del que lo construyó.

## 5. Método y comprobaciones

1. **Búsqueda** (`codigo/s932ap.c`, C).
   - Una criba por bloques de $2^{20}$ centros $c$ suma $\lfloor256\log_2 p\rfloor$ por cada potencia $p^e\mid c$ con $p\le1000$. Los candidatos se factorizan exactamente por división.
   - Para cada $c$ liso y cada $1\le a\le40$ con $c\pm a$ lisos, comprueba con aritmética de 128 bits que no hay primos entre $c^2-a^2$ y $c^2$.
   - Busca $q$ y $p$ y exige $q-p>\max\{P^+(c-a),P^+(c),P^+(c+a)\}$. Cuenta además todos los $n$ admisibles del hueco.
   - Por encima de $\psi_{13}$ el programa usa las 13 pruebas solo como filtro, y por eso esos extremos se certifican aparte.
2. **Verificador desde la definición** (`codigo/verify932.py`, Python, solo biblioteca estándar; no usa la construcción).
   - Para cada $p$ prueba que es primo, y prueba que cada entero desde $p+1$ es compuesto hasta llegar a un primo $q$.
   - Lista todos los $n\in(p,q)$ cuyos factores son $<g$, dividiendo por todos los primos $<g$.
   - Por encima de $\psi_{13}$ solo acepta un primo con certificado de Pocklington, que comprueba él mismo.
   - Resultado: **527 de 527 buenos**, y $q$, $g$ y el número de $n$ admisibles coinciden con la búsqueda en todos.
3. **Segunda prueba de primalidad** (`codigo/pock932.py`). Construye certificados de Pocklington para los 1054 extremos $p,q$ (3654 certificados, contando los recursivos). Todos resultan primos. El programa factoriza $N-1$ por división y con el método rho de Pollard. Esa factorización no se da por buena sin más: cada factor usado se vuelve a certificar.
4. **Controles.**
   - El verificador reproduce los 60 primeros términos del censo y su último término, y rechaza $p=11$.
   - El programa de Pocklington declara compuestos el pseudoprimo fuerte $\psi_{13}$ y $3\,215\,031\,751$.
   - `codigo/brute1.py` rehace por fuerza bruta (factorización completa por división de cada entero del hueco) el testigo $1\,021\,490\,233\,273$.
   - El resultado 3 compara la búsqueda con el censo.
5. **Comprobación independiente** (Claude Opus 5.5). Un programa escrito aparte desde la definición (`codigo/comprobacion_independiente/c932.py`, biblioteca estándar, 1 s) no usa ni la construcción ni los certificados de arriba. Para los 527 primos de `datos/testigos.txt` demuestra que $p$ y $q$ son primos (Miller–Rabin con 13 bases por debajo de $\psi_{13}$; por encima, Pocklington con su propia factorización de $N-1$, en los 10 extremos de los 5 testigos mayores). Comprueba con un testigo de Fermat o un factor pequeño que todos los enteros entre $p$ y $q$ son compuestos y cuenta por división los $n$ con $P^+(n)<g$. Los 527 son buenos, con los mismos $q$, $g$ y recuento; la tabla por décadas coincide. Control: rechaza tres líneas falsas (recuento erróneo, $q$ que no es el primo siguiente, un primo que no es bueno). Salida en `datos/comprobacion_independiente.txt`.
6. **Qué descansa en un solo programa:** solo *qué* testigos se hallaron y los recuentos por ventana de `datos/ventanas.txt`. No afirmo que esas ventanas estén agotadas. Cada primo bueno que afirmo lo comprueba el verificador independiente, y sus extremos tienen además un certificado de Pocklington.

## 6. Observación heurística (c): esta familia sola no sugiere infinitud

Usemos el modelo de Cramér: un entero $\approx N$ es primo con probabilidad $1/\log N$, de forma independiente. Cuento los centros $c\in[C,2C]$ con $c-a$, $c$ y $c+a$ lisos respecto de $y$ y con un hueco de longitud mayor que $y$ alrededor de $c^2$. Su número esperado es, salvo factores polilogarítmicos,
$$C\rho(u)^3e^{-y/(2\log C)},\qquad u=\log C/\log y.$$
Con $y=(\log C)^A$ eso es
$$C^{\,1-3/A-(\log C)^{A-2}/2+o(1)},$$
y el exponente es $\le-1/2+o(1)$ para todo $A$.

La suma sobre $C=2^j$ converge: la familia daría, en media, solo un número finito de primos buenos. La abundancia que se ve hasta $10^{27}$ sería, pues, un efecto de números pequeños. La infinitud tendría que venir de pares lisos sin esta estructura.

Los rendimientos por ventana de `datos/ventanas.txt` bajan:

| centros | cerca de | testigos |
|---|---|---|
| $10^{10}$ | $10^{10}$ | 89 |
| $5\cdot10^{11}$ | $10^{13}$ | 3 |
| $6\cdot10^{11}$ | $3{,}2\cdot10^{13}$ | 1 |
| $3\cdot10^{11}$ | $10^{14}$ | 0 |

Esto es solo heurística.

## 7. Qué queda abierto

- Si hay infinitos primos buenos.
- El censo por encima de $10^{12}$.
- El menor primo bueno por encima de $10^{12}$. El menor que conozco, $1\,016\,160\,822\,109$, se deduce de los datos de 2022, pero nadie ha recorrido $[10^{12};\,1{,}016\cdot10^{12}]$.
- Si los datos de 2022 completos, con sus 101 archivos, dan muchos más primos buenos: solo comprobé cinco archivos.

## 8. Reproducir

```
cc -O3 -march=native -o s932ap s932ap.c -lm
./s932ap 1773300000000 36700000000 1000 40         # c0, número de centros, cota B, a máximo (unos 2 min)
./s932ap 31622776601684 300000000000 1000 40 1     # por encima de psi_13 (unos 12 min)
python3 -I pock932.py datos/testigos.txt cert.txt                                 # certificados, unos segundos
python3 -I verify932.py datos/testigos.txt datos/certificados_pocklington.txt     # 527 GOOD, unos segundos
python3 -I comprobacion_independiente/c932.py datos/testigos.txt                  # comprobación de Claude Opus 5.5
```

`verify932.py` acepta cualquier lista de primos, uno por línea o en campos `p=`. Las 25 ventanas recorridas, con sus parámetros, están en `datos/ventanas.txt`.

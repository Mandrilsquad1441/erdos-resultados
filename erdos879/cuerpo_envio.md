# Erdős #879: valores exactos certificados de $G(n)$ hasta $10^{11}$, tabla completa hasta $10^7$ y umbral explícito del teorema de estructura

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos879 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Cálculo exacto con certificados primal–dual comprobables, más una comprobación explícita de las hipótesis numéricas de un teorema ya formalizado por otro autor. No resuelve la parte I del problema.

## 1. Enunciado y notación

Un conjunto $A\subseteq\{1,\dots,n\}$ es *admisible* si sus elementos son coprimos dos a dos. $G(n)$ es la mayor suma de un conjunto admisible (OEIS A186736) y $H(n)=\sum_{p<n}p+n\,\pi(\sqrt n)$. Erdős y Van Lint preguntan (I) si $G(n)>H(n)-n^{1+o(1)}$ y (II) si los conjuntos óptimos deben contener enteros con muchos factores primos.

Un primo $p$ es *pequeño* si $p^2\le n$ y *grande* si $p^2>n$. $P_n(p)$ es la mayor potencia de $p$ que no pasa de $n$, y $R=\lfloor\sqrt n\rfloor$.

## 2. Qué se sabía

Búsqueda hecha el 25 de diciembre de 2026; última relectura de erdosproblemaday.com/problem/879 y último listado de repositorios de GitHub («erdos 879», orden por actualización): ambos a las 16:54 UTC (17:54 CET) del 25 de diciembre de 2026; la página del sitio sigue mostrando un solo envío (D. Balsa) y el repositorio más reciente es el de rolottr (08:05 UTC, commit 95d582e). No se ha leído erdosproblems.com.

- OEIS A186736: $G(n)$ para $n\le 2500$ (fichero b).
- Informe de P. White en erdosproblemaday.com/report/879: todos los $n\le 5000$ y muestras hasta $500\,000$; reducción a un emparejamiento entre primos pequeños y grandes.
- D. Balsa (envío verificado en el sitio): $G(20\,000)$, $G(50\,000)$, $G(100\,000)$.
- rolottr/erdos-879-exact-a186736 (GitHub, 25 dic 2026, commit 95d582e): **todos** los $n\le 100\,000$ con certificados primal–dual enteros y exclusión estricta de los elementos con dos primos pequeños. La idea del certificado dual de este envío es la misma que la suya.
- 0143g/erdos-879: $G$ exacto en $10^3,\dots,10^6$ ($G(10^6)=37\,717\,171\,223$) y cotas voraces hasta $10^{10}$.
- K. Kitamura (Lean): para $n$ grande todo elemento de un óptimo tiene a lo sumo dos factores primos (respuesta negativa a II para $n$ grande).
- T. Övül (tunaovul/erdos879-coprime-structure-lean, 21 dic 2026): teorema en Lean, **para $n$ suficientemente grande**, de que ningún elemento de un conjunto óptimo es divisible por dos primos pequeños distintos. Su fichero `Proof.lean` contiene la versión parametrizada `struct_of_supply`: la conclusión vale para cada $n\ge 115\,248$ que cumpla dos desigualdades de «suministro» (sección 3.3). Su README dice que el argumento informal con cotas explícitas da $n\ge 150\,000$ y que los cálculos exactos «sugieren» que vale para todo $n\ge1$, y avisa de que ninguna de las dos cosas forma parte del teorema de Lean. No he encontrado publicada la comprobación de esas desigualdades ni el tramo $100\,000<n<150\,000$.

**Lo nuevo es** (i) el valor exacto de $G(N)$, con certificado comprobable, en trece puntos nuevos: $N=2\cdot10^6,5\cdot10^6,10^7,2\cdot10^7,\dots,10^{10}$ y $10^{11}$ (lo público exacto llegaba a $10^6$); (ii) la tabla de $G(n)$ para **todos** los $n\le 10^7$ (lo público llegaba a $10^5$), con exclusión estricta de los elementos con dos primos pequeños en cada $n$; (iii) la comprobación explícita de que las dos desigualdades de suministro de Övül valen para todo $n\ge 136\,957$ (y que la primera falla en $n=136\,956$), lo que, **módulo su teorema de Lean `struct_of_supply`**, da el teorema de estructura para todo $n\ge1$ sin excepciones. Los métodos (dualidad débil, emparejamiento) son estándar y el certificado es del mismo tipo que el de rolottr; lo que se aporta es el alcance y el cierre del tramo finito.

## 3. Resultados

### 3.1 Valores exactos (d)

Para cada $N$ de la tabla hay un fichero de certificado y un verificador independiente del programa que lo produjo; el verificador recorre con criba **todos** los $m\le N$.

| $N$ | $G(N)$ | $H(N)-G(N)$ |
|---|---|---|
| $10^5$ (público) | 460762887 | 133650 |
| $2\cdot10^5$ (público) | 1726545007 | 255806 |
| $5\cdot10^5$ (público) | 9976565608 | 670587 |
| $10^6$ (público) | 37717171223 | 1230800 |
| $2\cdot10^6$ | 143356988329 | 2840593 |
| $5\cdot10^6$ | 840244670076 | 7023032 |
| $10^7$ | 3207771163479 | 13830877 |
| $2\cdot10^7$ | 12284688015016 | 29803036 |
| $5\cdot10^7$ | 72664860143438 | 88486839 |
| $10^8$ | 279332542770589 | 147616687 |
| $2\cdot10^8$ | 1075539486054752 | 313942582 |
| $5\cdot10^8$ | 6406024702715532 | 784817044 |
| $10^9$ | 24742911473313288 | 1618941247 |
| $2\cdot10^9$ | 95682895451490013 | 3241792027 |
| $5\cdot10^9$ | 572875956503107112 | 7925056402 |
| $10^{10}$ | 2220918335365310454 | 17216418784 |
| $10^{11}$ | 201469806875191934368 | 168552746646 |

El cociente $(H-G)/N$ pasa de $1{,}23$ en $10^6$ a $1{,}38$, $1{,}48$, $1{,}62$, $1{,}72$ y $1{,}69$ en $10^7,\dots,10^{11}$. Es un dato compatible con la parte I; no prueba nada sobre ella.

En los diecisiete casos el verificador da además que todo $m\le N$ con tres o más factores primos distintos, o con dos primos pequeños distintos, tiene holgura dual positiva (en $10^{11}$, al menos $9{,}9\cdot10^{10}$), así que no pertenece a ningún conjunto óptimo (lema 1).

### 3.2 Tabla completa hasta $10^7$ (d), con el lema 2 (a)

Para cada $n$ con $1\le n\le 10^7$ el programa `alln879` halla $G(n)$ y un certificado dual, y lo valida con las condiciones del lema 2. Resultado: ningún fallo en los $10^7$ valores; suma primal igual a cota dual en todos; y la holgura dual de todo $m\le n$ con dos primos pequeños distintos es $\ge1$ en todos los $n$ (el mínimo es 2, en $n=50$; para $n>10^6$ la holgura mínima pasa de $8{,}8\cdot10^5$). Para $n<9$ no hay tales $m$. La tabla es creciente y su SHA-256 está en `datos/`. En consecuencia, para todo $n\le10^7$, todo elemento de todo conjunto óptimo es $1$, una potencia de primo o $p^aq$ con $p$ pequeño y $q$ grande.

### 3.3 Las desigualdades de suministro y el teorema para todo $n$ (b)+(d)

Övül define, para naturales $u,v,K,n$,

$$\mathrm{Supply}(u,v,K,n):\quad \forall d\ge1,\ Kd^2\le n\ \Rightarrow\ \pi(\lfloor vd/u\rfloor)+1+\pi(\lfloor un/(vd)\rfloor)\le\pi(\lfloor n/d\rfloor),$$

y prueba en Lean (`struct_of_supply`): si $n\ge115\,248$ y valen $\mathrm{Supply}(5,9,6,n)$ y $\mathrm{Supply}(12,13,48,n)$, ningún elemento de un conjunto óptimo es divisible por dos primos distintos $p,r$ con $p^2\le n$, $r^2\le n$.

**Teorema B** (d) + cotas de Dusart. $\mathrm{Supply}(5,9,6,n)$ y $\mathrm{Supply}(12,13,48,n)$ valen para todo $n\ge136\,957$. $\mathrm{Supply}(5,9,6,n)$ es falsa en $n=136\,956$.

**Corolario C** (b: módulo `struct_of_supply` de Övül, que no he recompilado; d: sección 3.2 para $n\le136\,956$). Para **todo** $n\ge1$, ningún elemento de un conjunto óptimo es divisible por dos primos pequeños distintos. Por tanto todo elemento de todo conjunto óptimo tiene a lo sumo dos factores primos distintos, para todo $n$ y no solo para $n$ grande.

## 4. Pruebas de los lemas

**Lema 1** (a, dualidad débil). Sean $u_p\ge0$ para los primos $p\le n$ con $\sum_{p\mid m}u_p\ge m$ para todo $2\le m\le n$. Entonces toda suma admisible es $\le 1+\sum_pu_p$. Si un conjunto admisible alcanza esa cota, es óptimo, y ningún $m$ con $\sum_{p\mid m}u_p>m$ está en un conjunto óptimo.

*Prueba.* Los elementos $\ge2$ de un conjunto admisible $A$ tienen conjuntos de divisores primos disjuntos, luego $\sum_{a\in A,a\ge2}a\le\sum_a\bigl(\sum_{p\mid a}u_p-s(a)\bigr)\le\sum_pu_p-\sum_as(a)$, con $s(a)=\sum_{p\mid a}u_p-a\ge0$. Si $G(n)=1+\sum u_p$, un óptimo obliga a $s(a)=0$ en todos sus elementos. $\square$

**Lema 2** (a, reducción). Sean $u_p=P_n(p)+\alpha_p$ para los primos pequeños y $u_q=q+\beta_q$ para los grandes, con $\alpha_p,\beta_q\ge0$. La hipótesis del lema 1 se cumple si:

- (B) para cada primo pequeño $p$, cada $a\ge1$ y cada primo grande $q$ con $p^aq\le n<p^{a+1}q$: $\alpha_p+\beta_q\ge(p^a-1)q-P_n(p)$;
- (A) para cada par de primos pequeños $p<p'$: o bien $u_p+u_{p'}\ge n$, o bien $\sum_{r\mid m}u_r\ge m$ para cada múltiplo $m\le n$ de $pp'$.

*Prueba.* Un $m\le n$ tiene a lo sumo un factor primo grande, y con exponente 1, porque el producto de dos primos grandes pasa de $n$. Si $m=p^b$, $u_p\ge P_n(p)\ge m$. Si $m=q$ es primo grande, $u_q\ge q$. Si $m=p^bq$, con $a\ge b$ el exponente máximo, (B) da $u_p+u_q\ge p^aq\ge m$. Si $m$ tiene dos primos pequeños $p<p'$, (A). $\square$

Para comprobar (B) sin recorrer todos los $q$: fijados $p$ y $a$, se recorren los primos $q$ del intervalo $(\max(R,n/p^{a+1}),\,n/p^a]$ de mayor a menor; al llegar a un $q$ con $\beta_q=0$ que cumple la desigualdad se puede parar, porque el miembro derecho decrece con $q$ y $\beta\ge0$.

*Primal.* Un emparejamiento entre primos pequeños y grandes ($p\mapsto q$, con $p^aq\le n$) da el conjunto admisible formado por $1$, los $p^aq$ emparejados, $P_n(p)$ para los pequeños sin pareja y los primos grandes sin pareja; su suma es $1+\sum_pP_n(p)+\sum_qq+\sum(p^aq-q-P_n(p))$. El certificado es válido cuando esta suma coincide con $1+\sum u_p$.

**Lema 4** (a). Sea $t\ge1$ y supongamos

$$C(u,v,K;t):\quad \pi(\lfloor u(t+1)/v\rfloor)+1+\pi(\lfloor v(t+1)/(uK)\rfloor)\le\pi(t).$$

Si $C(u,v,K;t)$ vale para todo $t\ge\lfloor\sqrt{Kn}\rfloor$, entonces vale $\mathrm{Supply}(u,v,K,n)$.

*Prueba.* Sea $d\ge1$ con $Kd^2\le n$ y $t=\lfloor n/d\rfloor$. Como $d\le\sqrt{n/K}$, $n/d\ge\sqrt{Kn}$ y $t\ge\lfloor\sqrt{Kn}\rfloor$. De $n/d<t+1$ sale $un/(vd)<u(t+1)/v$, y de $d\le n/(Kd)<(t+1)/K$ sale $vd/u<v(t+1)/(uK)$. Como $\pi$ es creciente, $C(u,v,K;t)$ implica la desigualdad de Supply para ese $d$. $\square$

**Lema 5** (b: cotas de Dusart, $\pi(x)\ge\frac{x}{\ln x}(1+\frac1{\ln x})$ y $\pi(x)\le\frac{x}{\ln x}(1+\frac{1{,}2762}{\ln x})$, usadas solo para $x\ge2{,}2\cdot10^7$; en ese rango se deducen del teorema 5.1 de Dusart 2018, $\frac{x}{\ln x}(1+\frac1{\ln x}+\frac2{\ln^2x})\le\pi(x)\le\frac{x}{\ln x}(1+\frac1{\ln x}+\frac2{\ln^2x}+\frac{7{,}59}{\ln^3x})$ para $x\ge88\,783$, porque $\frac{2}{\ln x}+\frac{7{,}59}{\ln^2x}\le0{,}15<0{,}2762$ si $\ln x\ge16{,}9$). $C(5,9,6;t)$ y $C(12,13,48;t)$ valen para todo $t\ge10^9-1$.

*Prueba.* Sean $y=t+1\ge10^9$, $L=\ln y$, $a_1=u/v$, $a_2=v/(uK)$, $d_i=-\ln a_i>0$, $c=1{,}2762$. Como $\pi(t)\ge\pi(y)-1$, basta $\pi(a_1y)+\pi(a_2y)+2\le\pi(y)$. Con $\ln(a_iy)=L-d_i$ y $\frac{L}{L-d}=1+\frac{d}{L-d}$, las cotas dan que basta $\varphi(L)\ge0$, donde

$$\varphi(L)=1-a_1-a_2+\frac1L-\sum_{i=1,2}\Bigl(\frac{a_i(d_i+c)}{L-d_i}+\frac{a_id_ic}{(L-d_i)^2}\Bigr)-2Le^{-L}.$$

Para $L>\max(d_1,d_2,1)$, $\varphi'(L)\ge-\frac1{L^2}+\sum_i\frac{a_i(d_i+c)}{(L-d_i)^2}\ge\frac{\sum_ia_i(d_i+c)-1}{L^2}$, que es $\ge0$ porque $\sum_ia_i(d_i+c)$ vale $1{,}78$ y $1{,}37$ en los dos casos. Luego $\varphi$ es creciente y $\varphi(\ln10^9)=0{,}1009$ y $0{,}0346$ respectivamente (aquí $(a_1,a_2)=(5/9,\,3/10)$ y $(12/13,\,13/576)$; $\max d_i=3{,}79<\ln10^9=20{,}7$). $\square$

**Prueba del teorema B.** El programa `supply879` da (d): $C(5,9,6;t)$ vale para todo $947\le t<10^9$ (falla en $t=946$) y $C(12,13,48;t)$ para todo $1447\le t<10^9$ (falla en $t=1446$). Con el lema 5, valen para todo $t\ge947$ y $t\ge1447$. Si $n\ge149\,469$ entonces $\lfloor\sqrt{6n}\rfloor\ge947$ (pues $947^2=896\,809\le6\cdot149\,469$) y $\lfloor\sqrt{48n}\rfloor\ge2678$, y el lema 4 da las dos desigualdades. Para $136\,957\le n\le149\,468$ el mismo programa comprueba las dos desigualdades literalmente, con todos los $d$; esa comprobación literal, hecha para $100\,000\le n\le400\,000$, da que la primera falla en 1330 valores de $n$, el último $136\,956$, y la segunda en ninguno. $\square$

**Prueba del corolario C.** Para $n\ge136\,957$ ($\ge115\,248$): teorema B y `struct_of_supply`. Para $n\le136\,956$: sección 3.2 y lema 1 (para $n\le100\,000$ también lo da, de forma independiente, la tabla pública de rolottr). $\square$

## 5. Método y comprobaciones

1. `solve879.c` construye, para cada primo pequeño y cada exponente, las aristas hacia los $K$ mayores primos grandes admisibles, resuelve el emparejamiento de peso máximo (método húngaro con un nodo ficticio por primo pequeño) y escribe los duales enteros y las parejas. Avisa si alguna lista truncada podría ser insuficiente (ninguna lo fue con el $K$ final).
2. `verify879.c` no comparte código de optimización con el anterior: lee el certificado, comprueba primalidad y que las parejas forman un conjunto admisible, y recorre con criba segmentada todos los $m\le N$ comprobando $\sum_{p\mid m}u_p\ge m$. Imprime suma primal, cota dual, número de violaciones (0 en todos) y holguras mínimas. Para $10^{11}$ se ejecutó en cinco tramos de $2\cdot10^{10}$ (unos 5 minutos cada uno) y `combine_chunks.py` suma con enteros de Python, porque $G(10^{11})$ no cabe en 64 bits.
3. Control negativo real: con $K=100$ el certificado de $10^{10}$ fue **rechazado** por el verificador (141 violaciones); con $K=1500$ pasa.
4. Controles con datos públicos: $G(10^5)$, $G(2\cdot10^5)$, $G(5\cdot10^5)$ coinciden con el informe del sitio; $G(10^6)$ y $H-G$ con 0143g; las holguras en $10^5$ ($93\,438$ y $90\,569$) con rolottr. La suma de primos implícita en $H(10^{10})$ y $H(10^{11})$ coincide con OEIS A046731.
5. Tabla completa: la salida de `alln879` coincide con el fichero b de OEIS ($n\le2500$), con la tabla pública de rolottr en los $100\,000$ valores $n\le10^5$, con las muestras del sitio y de Balsa, y con los valores certificados de la sección 3.1 en $10^6$, $2\cdot10^6$, $5\cdot10^6$ y $10^7$. Además, el par `solve879`+`verify879` (criba completa, otro código) se ejecutó para **todos** los $n$ de 2 a $14\,000$ y para **todos** los $n$ de $100\,001$ a $136\,956$ (el tramo que necesita el corolario C y que no cubre la tabla pública), y para 12 valores al azar entre $136\,958$ y $10^7$: mismo $G(n)$ en todos, 0 violaciones, y en el tramo $100\,001$–$136\,956$ holgura mínima $86\,497$ para los $m$ con dos primos pequeños y $93\,406$ para los de tres o más factores primos. `check_cert.py` (Python puro, sin criba segmentada) revalida los certificados de $10^6$ y $10^7$. `supply_check.py` (Python puro) reproduce los últimos fallos $t=946$, $t=1446$ y $n=136\,956$ de `supply879` en el rango $t<3\cdot10^6$, $n\le160\,000$.
6. `supply879.c` lleva una autocomprobación de $\pi$ ($\pi(10^6)=78\,498$, etc.; además $\pi(10^9)=50\,847\,534$). `tail_check.py` evalúa $\varphi$.
7. `brute879.py` (programación dinámica literal) coincide con la tabla para $n\le45$.
8. **Comprobación independiente** (Claude Opus 5.5). Escribí mis propios programas sin leer `solve879.c`, `verify879.c`, `alln879.c` ni `supply879.c`: `codigo/comprobacion_independiente/`, con la salida en `datos/comprobacion_independiente.txt`.
   - `c879.c` comprueba cada certificado con una división en casos que cubre todo $m\le N$: $m=p^b$; $m$ con dos primos pequeños (basta $u_p+u_{p'}\ge N$, con los dos $u$ menores); $m=q$; y $m=p^bq$. En este último caso, para $\beta_q=0$ el peor $q$ es el mayor primo $\le N/p^b$, y los $q$ con $\beta_q>0$ se comprueban uno a uno. La primalidad la decide Miller–Rabin determinista. La suma de los primos grandes sale de mi propia implementación del método de Lucy; las sumas hasta $10^5,\dots,10^{11}$ coinciden con OEIS A046731. Resultado: los 17 certificados son válidos (primal = dual) y dan exactamente los 17 valores de la tabla de la sección 3.1. También recalculé $H(10^{11})-G(10^{11})=168\,552\,746\,646$.
   - Control negativo: si se resta 1 a un solo $u_p$ o a un solo $\beta_q$, el programa debe encontrar una violación, porque si no habría una cota dual menor que la suma primal. La encontró en las 1 620 perturbaciones probadas, en $N=10^5,10^6,10^7,10^9,10^{10}$.
   - `lit879.c` recorre literalmente todos los $m\le N$, factorizando con criba, para los diez certificados hasta $10^8$: 0 violaciones.
   - `sup879.c` (criba propia hasta $10^9$, $\pi(10^9)=50\,847\,534$) reproduce el teorema B. $C(5,9,6;t)$ falla por última vez en $t=946$ y $C(12,13,48;t)$ en $t=1446$, entre $1\le t<10^9-1$. $\mathrm{Supply}(5,9,6,n)$, literal, falla en 1 330 valores de $100\,000\le n\le400\,000$, el último $136\,956$, y $\mathrm{Supply}(12,13,48,n)$ en ninguno.
   - `tail879.py` reproduce $\varphi(\ln10^9)=0{,}1009$ y $0{,}0346$ y las constantes de monotonía $1{,}78$ y $1{,}37$. Rehíce a mano la deducción de $\varphi$ y de su derivada. Las dos cotas de $\pi(x)$ que usa el lema 5 son también las clásicas de Dusart (1999): la inferior vale para $x\ge599$ y la superior para $x>1$.
   - Leí en el `Proof.lean` de Övül la definición de `Supply` y el enunciado de `struct_of_supply` ($n\ge115\,248$). Coinciden con los de la sección 3.3. No compilé su proyecto.
   - **No lo cubre mi comprobación:** la tabla de todos los $n\le10^7$ (§3.2) y el tramo $100\,001\le n\le136\,956$ que usa el corolario C. Ahí siguen valiendo solo los programas del punto 5, y la tabla de rolottr para $n\le10^5$.

**Qué no está comprobado.** No he compilado el proyecto Lean de Övül: he leído el enunciado de `struct_of_supply` en su `Proof.lean` y las definiciones de `Statement.lean` (conjunto admisible y óptimo, que coinciden con las de la sección 1) y me apoyo en ese teorema tal como está publicado; no sé por mi cuenta que compile. La cota de Dusart 2018 (teorema 5.1) la he tomado tal como la cita Wikipedia («Prime-counting function»), sin abrir el artículo. **Descansan en un solo programa:** la tabla completa para $136\,957\le n\le10^7$ (solo `alln879` más el lema 2, salvo los 12 valores al azar y los cuatro de la sección 3.1), y la comprobación de $C(\cdot;t)$ para $3\cdot10^6\le t<10^9$ (solo `supply879`; después la repitió el programa del punto 8). El corolario C usa la tabla solo hasta $136\,956$, tramo contrastado con un segundo programa o con la tabla de rolottr, pero sí depende de `supply879` hasta $10^9$ (repetido en el punto 8) y del lema 5. Los valores de $2\cdot10^6$ en adelante no tienen contraste externo (nadie los había publicado); descansan en el par resolvedor/verificador, ambos escritos por el mismo modelo. Todo se ejecutó en una sola máquina.

## 6. Qué queda abierto

La parte I ($G(n)>H(n)-n^{1+o(1)}$) sigue abierta; la tabla solo aporta datos. El corolario C depende del teorema de Lean de otro autor; una formalización de las dos desigualdades de suministro para $n\ge136\,957$ lo haría incondicional.

## 7. Reproducir

```
cc -O3 -o solve879 solve879.c; cc -O3 -o verify879 verify879.c
cc -O3 -o alln879 alln879.c;   cc -O3 -o supply879 supply879.c
./verify879 ../datos/certs/cert_10000000000.txt      # unos 90 s
./solve879 10000000 1500 c.txt && ./verify879 c.txt
./alln879 1 1000000 40 > tabla.txt                   # aprox. 1,5 min; hasta 10^7, 23 min
./supply879 1000000000 100000 400000                 # 10 s, unos 100 MB
python3 -I tail_check.py; python3 -I supply_check.py 3000000 100000 160000
sh run_range_slack.sh 100001 136956 > salida.txt     # 8 min
python3 -I combine_chunks.py ../datos/certs/cert_100000000000.txt ../datos/logs/verify_100000000000_chunks.log
```

Formato del certificado: `N n`, `GAIN g`, `SMALL k` y $k$ líneas `p u_p`, `BETA k` y líneas `q beta_q` (los demás primos grandes tienen $\beta=0$), `PAIRS k` y líneas `p a q`.

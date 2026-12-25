# Erdős #40: ningún conjunto débilmente de Sidon de 121 términos cumple $a_k\le k^2$; por tanto $\psi(m)=4$ para $121\le m\le 481$

**Tipo:** resultado parcial. Un lema nuevo (a) cuya prueba termina en una desigualdad numérica comprobada con aritmética entera exacta (d), y un testigo nuevo (d). **No** decide #40 ni la conjetura general de Erdős–Turán ($\psi(m)\to\infty$).

## 1. Enunciado y notación

#40 pregunta para qué $g(N)\to\infty$ la condición $|A\cap\{1,\dots,N\}|\gg N^{1/2}/g(N)$ obliga a $\limsup 1_A\ast 1_A(n)=\infty$. El informe del sitio (/report/40) usa el modelo finito de Grekos, Haddad, Helou y Pihko (GHHP):
$$\psi(m)=\min_{0\le a_1<\dots<a_m,\ a_k\le k^2}\ \max_n r_A(n),\qquad r_A(n)=\#\{(a,b)\in A^2:\ a+b=n\}$$
(pares ordenados). GHHP prueban que $\psi$ es no decreciente y que la conjetura general de Erdős–Turán equivale a $\psi(m)\to\infty$.

$A$ es **débilmente de Sidon** si las sumas $a_i+a_j$ con $i<j$ son distintas dos a dos. Cada suma $a_i+a_j$ ($i<j$) aporta 2 a $r_A$ y cada $2a_i$ aporta 1, así que $\max_n r_A(n)\le3$ si y solo si $A$ es débilmente de Sidon. Sea $M_3=\max\{m:\psi(m)\le3\}$, la mayor longitud de un conjunto débilmente de Sidon con $a_k\le k^2$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **GHHP** (Int. J. Combin. 2014, art. 826141): $\psi(m)=2$ para $2\le m\le22$, y $\psi(m)\le4$ para $m\le435$, por un conjunto voraz $B$ de 435 términos con $r_B\le4$.
- **Informe del sitio** (/report/40, 27-07-2026): un testigo de 25 términos con $r\le3$ y la reducción de compacidad por el lema de König.
- **Fernando Moreno Ruiz**, envío xjgec9 (23-12-2026, verificado): $\psi(m)=3$ para $23\le m\le28$. Conjetura que $M_3=28$, con evidencia que él mismo llama débil. En su artículo observa que no ha comprobado que $M_3$ sea finito.
- **K. O'Bryant**, arXiv:2606.28651, Teorema 1: si un conjunto infinito tiene cada diferencia positiva representada a lo sumo $g$ veces, entonces $\liminf A(n)/\sqrt{n/\log n}\le(2/\sqrt{\log2})\sqrt g$. Por el lema 1 de abajo, un conjunto débilmente de Sidon cumple esto con $g=2$. Como $a_k\le k^2$ da $A(n)\ge\sqrt n-1$, König implica $M_3<\infty$ (b). Pero ese argumento no da ninguna cota explícita. (El §7 del informe dice que O'Bryant no se aplica; es cierto para $r\le4$, no para $r\le3$.)
- **No encontré** ninguna cota explícita de $M_3$, ningún valor exacto de $\psi(m)$ para $m\ge29$, ni ningún conjunto con $r\le4$ y $a_k\le k^2$ de más de 435 términos.
  - Busqué en las páginas y envíos de este sitio para #40 (solo existe xjgec9), en los datos de MathMining (una sola fila para #40, la de xjgec9) y en la wiki y la biblioteca de plasma-ai/erdos (E0040, `status.json` y las fichas de O'Bryant).
  - También en GitHub (repositorios e issues con «weak Sidon», «Grekos Haddad Helou Pihko» y «erdos 40»; la búsqueda de código devolvió el error 429 por límite de uso), en los issues de teorth/erdosproblems, en `pw/erdosproblemaday-verification` (no tiene carpeta para 40), en arXiv («weak Sidon»), en dos búsquedas web y en OEIS.
  - En OEIS no aparecen el conjunto voraz $0,1,2,3,5,7,11,15,23,\dots$ ni el testigo de Moreno. Sí está A345731, que da el menor diámetro de un conjunto débilmente de Sidon con $k\le16$ elementos.

## 3. Resultados

**Teorema 1 (a, con una desigualdad comprobada en aritmética exacta (d)).** No existe ningún conjunto débilmente de Sidon $0\le a_1<\dots<a_{121}$ con $a_k\le k^2$ para $k\le121$. Por tanto $M_3\le120$, y $\psi(m)\ge4$ para todo $m\ge121$.

La versión sin topes (lemas 1–3, sin el lema 4) da lo mismo para 130 términos. Es la forma más fácil de comprobar.

**Teorema 2 (d).** El fichero `datos/testigo_r4_481.txt` contiene $481$ enteros $0=a_1<\dots<a_{481}$ con $a_k\le k^2$ y $\max_n r_A(n)=4$. Por tanto $\psi(m)\le4$ para todo $m\le 481$. Como $\min_k(k^2-a_k)=1$, el conjunto trasladado $A+1$ también sirve si se exige $a_1\ge1$.

**Corolario.** $\psi(m)=4$ para $121\le m\le 481$. La tabla queda así:

| $m$ | $\psi(m)$ | fuente |
|---|---|---|
| $2$–$22$ | 2 | GHHP |
| $23$–$28$ | 3 | Moreno (xjgec9) |
| $29$–$120$ | 3 o 4 | abierto |
| $121$–$435$ | **4** | ≥4: teorema 1 (nuevo); ≤4: GHHP |
| $436$–$481$ | **4** | teoremas 1 y 2 (nuevos) |
| $>481$ | $\ge4$ | teorema 1 (nuevo) |

## 4. Pruebas

Sea $A=\{a_1<\dots<a_m\}$ débilmente de Sidon. Para $d\ge1$, $\nu(d)=\#\{(a,b)\in A^2: b-a=d\}$.

**Lema 1 (a).** $\nu(d)\le2$. Si $\nu(d)=2$, los dos pares son $(x-d,x)$ y $(x,x+d)$ para cierto $x\in A$. Cada $x$ es el centro de a lo sumo una progresión $x-d,x,x+d$ en $A$. En consecuencia hay a lo sumo $m-2$ valores de $d$ con $\nu(d)=2$.
*Prueba.* Sean $(a,b)\ne(c,e)$ con $b-a=e-c=d$. Entonces $a+e=b+c$. Si $a\ne e$ y $b\ne c$, la propiedad débil de Sidon da $\{a,e\}=\{b,c\}$; como $a\ne b$, sería $a=c$ y $b=e$, el mismo par. Luego $a=e$ (pares $(a-d,a),(a,a+d)$) o $b=c$ (pares $(a,b),(b,b+d)$). Un tercer par tendría que ser contiguo a los otros dos de esa forma, lo cual es imposible. Si $x$ fuera centro de dos progresiones con razones $d\ne e$, se tendría $(x-d)+(x+d)=(x-e)+(x+e)$ con pares distintos. Por último, el mínimo y el máximo de $A$ no son centros, y $d\mapsto$ centro es inyectiva. $\square$

**Lema 2 (a).** Para $u\ge1$ sea $w_y=|A\cap[y,y+u-1]|$. Entonces
$$\sum_y w_y^2=um+2\sum_{d=1}^{u-1}\nu(d)(u-d)\ \le\ UB:=um+u(u-1)+2\sum_{d=1}^{\min(m-2,\,u-1)}(u-d).$$
*Prueba.* $\sum_y w_y^2=\sum_{a,b\in A}\max(0,u-|a-b|)$. Por el lema 1, a lo sumo $m-2$ valores de $d$ tienen $\nu(d)=2$ y los demás $\nu(d)\le1$. Como $u-d$ decrece, el peor caso es que los dobles sean $d=1,\dots,m-2$. $\square$

**Lema 3 (a).** Supongamos $0\le a_1$ y $a_k\le k^2$. Sean $Y=\{-u+1,\dots,m^2\}$, $g(t)=\min(u,\max(0,t+u-1))$, $c(q)=\sum_{k=1}^m g(q-k^2)$ y $\delta_y=c(y+1)-c(y)$. Para toda sucesión no creciente $(\lambda_y)_{y\in Y}$ se cumple $\sum_{y\in Y}\lambda_yw_y\ge\sum_{y\in Y}\lambda_y\delta_y$.
*Prueba.* Como $A\subset[0,m^2]$, solo las ventanas con $y\in Y$ pueden ser no vacías. Sea $C(q)=\sum_{y\in Y,\,y<q}w_y$. Cada $a\in A$ está en las ventanas $y\in[a-u+1,a]$, luego $C(q)=\sum_{a\in A}g(q-a)\ge c(q)$, porque $g$ es no decreciente y $a_k\le k^2$. En los extremos hay igualdad: $C(-u+1)=c(-u+1)=0$ y $C(m^2+1)=c(m^2+1)=um$. Por sumación de Abel,
$$\sum_y\lambda_yw_y=\lambda_{m^2}\,um+\sum_{y=-u+2}^{m^2}(\lambda_{y-1}-\lambda_y)\,C(y),$$
y lo mismo vale con $c$ y $\delta$. Los coeficientes $\lambda_{y-1}-\lambda_y$ son $\ge0$ y $C\ge c$. $\square$

**Lema 4 (topes, a).** Si $B$ es débilmente de Sidon, $|B|=k\ge2$ y $B$ cabe en $n$ enteros consecutivos, entonces $\binom k2-(k-2)\le n-1$. Sea $F(n)$ el mayor $k$ que cumple esto. Entonces $w_y\le U_y:=F(n_y)$, con $n_y=|[y,y+u-1]\cap[0,m^2]|$.
*Prueba.* Todo subconjunto de un conjunto débilmente de Sidon lo es. Las $\binom k2$ diferencias positivas de $B$ están en $[1,n-1]$, y por el lema 1 toman al menos $\binom k2-(k-2)$ valores distintos. Además $A\cap[y,y+u-1]\subset[y,y+u-1]\cap[0,m^2]$. $\square$

**Lema 5 (a).** Para toda $\lambda$ no creciente,
$$\sum_y w_y^2\ \ge\ LB(\lambda):=\sum_{y\in Y}\Big[2\lambda_y\delta_y+\min_{w\in\mathbb Z,\ 0\le w\le U_y}(w^2-2\lambda_yw)\Big].$$
*Prueba.* Para cada $y$ se tiene $w_y^2=2\lambda_yw_y+(w_y^2-2\lambda_yw_y)$, y $w_y$ es un entero en $[0,U_y]$. Basta sumar en $y$ y aplicar el lema 3. Sin topes se usa $w^2-2\lambda w\ge-\lambda^2$. $\square$

**Prueba del teorema 1.** Tomamos $m=121$ y $u=1370$. El programa `cert40.py` construye una $\lambda$ no creciente: se elige numéricamente por *pool-adjacent-violators* y resulta tomar valores semienteros. El programa comprueba que es no creciente y calcula en enteros exactos $LB(\lambda)=2\,353\,268>UB=2\,353\,080$, lo que contradice los lemas 2 y 5. Si existiera un conjunto de $m'\ge121$ términos, sus 121 primeros términos lo serían de uno de 121. Sin topes: $m=130$, $u=1488$ y $LB-UB=1735{,}72\ldots>0$. $\square$

## 5. Método y comprobaciones

1. **`cert40.py`** (Python, enteros exactos, $\lambda=\Lambda/10^6$ con $\Lambda$ entero). En modo sin topes, para $m=130$ y $u=1488$, da $Q^2LB=2\,772\,247\,722\,216\,374\,772$ frente a $Q^2UB=2\,770\,512\cdot10^{12}$. En modo con topes, para $m=121$ y $u=1370$, da un margen de $+188$ exacto. $c(q)$ se calcula con diferencias segundas y se comprueba contra la suma directa.
2. **Segunda implementación independiente.** Otra instancia de Claude, sin ver mi código y solo con el enunciado matemático, programó y revisó la prueba (`codigo/ref/`). No encontró errores en los lemas.
   - `ref_lb.c` (__int128, $\lambda$ en múltiplos de $2^{-24}$) da el margen $1735{,}722216$ para $m=130$ y $u=1488$. Para $m=129$ no certifica ningún $u\in[1,6000]$.
   - `ref_capdual.c` ($\lambda$ semientera, PAV propio) y `ref_capcheck.py` (fracciones exactas, mínimo en $w$ por enumeración) dan $2\,353\,268$ frente a $2\,353\,080$ para $m=121$.
   - El óptimo entero primal con los mismos topes (`ref_intmin_box.c`) coincide con el dual. Así que ninguna $\lambda$ certifica $m=120$ con estos topes: el mejor margen es $-3748$ en $u=1348$, y ningún $u\le3200$ da un margen positivo.
3. **El método no certifica nunca donde sí hay conjuntos.**
   - Para $a_k\le k^2$ y $m\le28$ (existen testigos), en los dos modos.
   - En dos modelos de juguete, $a_k\le\lfloor k^2/2\rfloor$ y $a_k\le\lfloor 2k^2/3\rfloor$. Una búsqueda exhaustiva en C (`wsdfs.c`) da longitudes máximas 10 y 16, y el certificado con topes empieza a funcionar en $m=17$ y $m=33$ respectivamente.
4. **Pruebas directas de las desigualdades.**
   - $LB\le\sum w^2$ para los 131 388 conjuntos débilmente de Sidon del modelo $\lfloor2k^2/3\rfloor$ (todas las longitudes de 3 a 16), con 10 valores de $u$. La enumeración en Python coincide en número con la de `wsdfs.c`.
   - $LB\le\sum w^2$ también para prefijos del testigo W1 de Moreno, para conjuntos aleatorios débilmente de Sidon y para 215 conjuntos con $a_k\le k^2$ (cuadrados, $k^2-1$, $k-1$ y aleatorios).
   - $\sum w^2\le UB$, $\nu\le2$, $\#$progresiones $\le m-2$ y los topes del lema 4 se cumplen en 300 conjuntos débilmente de Sidon con 7 valores de $u$.
   - La otra instancia comprobó por fuerza bruta que $F(n)$ es mayor o igual que el máximo real para $n\le22$.
5. **Testigo.**
   - El voraz de GHHP, regenerado por dos programas (`greedy.c` y `ref_greedy.c`), da 435 términos con $b_{435}=188\,667$, y $b_{436}=190\,190>436^2$.
   - Un voraz aleatorizado (`rgreedy.c`, que con probabilidad pequeña salta el menor candidato admisible), seguido de reinicios desde prefijos del mejor (`rgreedy2.c`), encontró $481$ términos.
   - `check_r4.py` recuenta literalmente todos los pares ordenados: la sucesión es creciente, $a_1=0$, $a_k\le k^2$ para todo $k\le 481$ y $\max r=4$.

## 6. Qué queda abierto

- $M_3\in[28,120]$; $\psi(m)\in\{3,4\}$ para $29\le m\le120$; para $m>481$ solo se sabe $\psi(m)\ge4$; y $\psi\to\infty$ (GET).
- Con estos topes el método no baja de 121: para $m=120$ el primal coincide con el dual y es negativo. Con los topes exactos de OEIS A345731 para ventanas cortas, el mismo cálculo da $m=120$ (margen $+1390$ en $u=1350$), pero eso depende de esos valores publicados (b) y no lo uso.
- En los modelos de juguete el umbral del método es entre 1,7 y 2 veces la longitud real. Esto sugiere (c) que $M_3$ está bastante por debajo de 120, de acuerdo con la conjetura $M_3=28$.

## 7. Reproducir

```
python3 cert40.py basic 130 1488      # sin topes
python3 cert40.py capped 121 1370     # con topes (teorema 1)
python3 cert40.py capped 120 1348     # falla (margen -3748)
python3 tests_T1T2.py; python3 tests_capped.py
cc -O3 -o wsdfs wsdfs.c && ./wsdfs 40 1 2 && ./wsdfs 40 2 3
python3 check_r4.py ../datos/testigo_r4_481.txt
cc -O3 -o ref_capdual ref/ref_capdual.c && ./ref_capdual 121 1370 1370
```

Las salidas están en `datos/`. El programa principal es `codigo/cert40.py`, de unas 150 líneas y sin dependencias.

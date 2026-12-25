# Erdős #629: $n(19)\le 118\,060\,850$ por una recomposición de bloques ya publicados, y 16 pares $(a,b)$ explícitos nuevos que no bajan ninguna otra cota

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos629 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, modesto. Es una cota superior constructiva para un solo valor de $k$, obtenida con reglas de composición conocidas a partir de bloques publicados por otros. **No** determina $n(k)$ para ningún $k$, no mejora $n(5)\le102$ ni $n(6)\le294$, y no dice nada sobre el crecimiento de $n(k)$.

## 1. Enunciado y notación

$n(k)$ es el menor número de vértices de un grafo bipartito que no es $k$-elegible (*$k$-choosable*). El problema pide determinar $n(k)$.

Sigo la notación de nik190799 y rolottr. Sean $A$ y $B$ familias finitas de conjuntos de colores. $(A,B)$ es un **$(a,b)$-par de tipo $(M,N)$** si $|A|=M$, $|B|=N$, cada conjunto de $A$ tiene $a$ colores, cada conjunto de $B$ tiene $b$ colores y

> toda manera de pintar los colores de azul y rojo deja un conjunto de $A$ todo azul o un conjunto de $B$ todo rojo.

**Lema 0.** Si existe un $(k,k)$-par de tipo $(M,N)$, entonces $n(k)\le M+N$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Literatura:** $n(2)=6$, $n(3)=14$, $n(k)\le k\,n(k-2)+2^k$ y por tanto $n(4)\le40$, $n(5)\le102$ (Hanson, MacGillivray y Toft, 1996); $n(k)\le 2m(k)$ (Erdős, Rubin y Taylor, 1980), con las cotas de $m(k)$ de Abbott–Moser, Abbott–Hanson y Aglave et al. (arXiv:1602.00218).
- **Este sitio:** el informe /report/629 (27-07-2026) trata $n(4)$; el único envío, 3yypha (Ivaj, 22-12-2026, VERIFIED), da cotas inferiores.
- **nik190799/math-proofs** (`erdos-629/upper-bounds/proof.md`, 23-12-2026): las reglas 1–4 de abajo y $n(8)\le2176$, $n(11)\le45562$, $n(12)\le96040$, $n(13)\le327146$, $n(14)\le835942$, $n(16)\le6400000$, $n(17)\le16446766$. En `lists-3-4/` prueba $n(3,4)=25$ con pares de tipos $(14,11)$ y $(16,9)$.
- **rolottr/erdos-629-bipartite-choosability-bounds** (24-12-2026): tres $(4,5)$-pares en 14 colores, de tipos $(33,32)$, $(23,56)$ y $(22,60)$, y con ellos $n(13)\le321002$, $n(14)\le815134$, $n(17)\le16443166$, **$n(19)\le120\,314\,316$** y $n(20)\le270608040$. Los mismos valores están en el envío `e5z9m4` de este sitio (N. F. Martini, 24-12-2026, VERIFIED el 25-12-2026).
- **Plasma AI** (wiki de plasma-ai/erdos, 2026): la «sustitución completa», de la que las reglas 1–3 son casos.
- **No encontré** ninguna cota para $n(19)$ menor que la de rolottr. Busqué en los envíos de este sitio, en MathMining (un solo envío sobre #629, el de Ivaj), en GitHub (repositorios «erdos-629» y «erdos 629 choosability», ordenados por fecha; los dos repositorios citados, releídos el 25-12-2026; búsqueda de código de `118060850` y `59030425` junto a «erdos», «bipartite» o «choosability»: 0 resultados) y en la wiki de plasma-ai/erdos. No leí erdosproblems.com. No consulté la tabla completa de Aglave et al.; los valores $2m(k)$ que cito los tomo de los dos repositorios.

## 3. Resultados

### Resultado 1 (b: riguroso módulo las reglas 1–4, que se prueban en la sección 4, y la comprobación exhaustiva de tres bloques)

$$n(19)\le 118\,060\,850 .$$

Mejora en $2\,253\,466$ (un 1,87 %) la cota $120\,314\,316$ de rolottr (envío `e5z9m4`). El ejemplo es un $(19,19)$-par de tipo $(59\,030\,425,\ 59\,030\,425)$. Bloques (todos publicados antes): $F$, el plano de Fano en ambos lados, $(3,3)$-par de tipo $(7,7)$; $H$, el $(5,5)$-par de tipo $(51,51)$ que da la regla 4 a partir de $F$; $W$, un $(4,5)$-par de tipo $(33,32)$ (el tipo es de rolottr; el fichero que adjunto lo encontró mi propia búsqueda y puede no ser el mismo par). Con $W'$ la imagen especular de $W$:

| paso | par | tamaños | tipo |
|---|---|---|---|
| 1 | $Y=\mathrm{OR}(W',H)$ | $(5,9)$ | $(32+51,\ 33\cdot51)=(83,\ 1683)$ |
| 2 | $\mathrm{AND}(Y,Y)$ | $(10,9)$ | $(83^2,\ 2\cdot1683)=(6889,\ 3366)$ |
| 3 | $D=\mathrm{AND}(\mathrm{OR}(H,H),\mathrm{OR}(H,H))$ | $(10,10)$ | $(102^2,\ 2\cdot2601)=(10404,\ 5202)$ |
| 4 | $X=\mathrm{OR}(\text{paso 2},\,D)$ | $(10,19)$ | $(6889+10404,\ 3366\cdot5202)=(17293,\ 17\,509\,932)$ |
| 5 | $F^2=$ regla 3 con $F$ dentro de $F$ | $(9,9)$ | $(2401,\ 2401)$ |
| 6 | regla 2 con $F^2$, $X$ y la imagen especular de $X$ | $(19,19)$ | $(2401\cdot17293+17\,509\,932)$ en cada lado |

$2401\cdot17293=41\,520\,493$, y $41\,520\,493+17\,509\,932=59\,030\,425$. El ejemplo de rolottr tiene la misma forma en el paso 6, con un $(10,19)$-par de tipo $(15990,\ 21\,765\,168)$ construido con su par $(22,60)$; aquí el $(10,19)$-par sale del par $(33,32)$.

### Resultado 2 (d: computacional, comprobado par a par)

Dieciséis pares explícitos, encontrados por búsqueda local, con tipos que no se obtienen de los bloques públicos ($p$, triángulo, $F$, los tres pares de rolottr y el par $(14,11)$ de nik190799) con las reglas 1–4. «Cierre» es el menor $N$ que esas reglas dan con a lo sumo el mismo $M$; para estas tres casillas lo calculé sin recortes.

| tamaños | colores | tipo nuevo $(M,N)$ | cierre con el mismo $M$ |
|---|---|---|---|
| $(3,4)$ | 10 | $(10,17)$ | 20 |
| $(3,4)$ | 11 | $(12,14)$ | 15 |
| $(3,4)$ | 11 | $(13,13)$ | 15 |
| $(3,4)$ | 10 | $(20,7)$ | 9 |
| $(4,4)$ | 12 | $(15,37)$ | 40 |
| $(4,4)$ | 12 | $(19,23)$ | 24 |
| $(4,5)$ | 14 | $(25,52)$, $(26,49)$, $(27,48)$, $(28,45)$, $(29,44)$ | 56, 56, 54, 52, 48 |
| $(4,5)$ | 14 | $(30,42)$, $(31,38)$, $(32,35)$, $(36,31)$, $(38,30)$ | 48, 44, 44, 32, 32 |

No incluí en el cierre otros pares públicos muy desequilibrados (los de nik190799 y de Allagan et al., arXiv:2612.00371, con 5 a 7 listas en un lado). Una prueba con los tipos que les atribuyo, sin haberlos comprobado ($(3,3)$ de tipo $(13,5)$, $(3,4)$ de tipo $(31,5)$, $(4,4)$ de tipo $(122,6)$, $(4,5)$ de tipo $(291,6)$), solo cambia dos entradas de la última columna (55 en vez de 56 para $M=26$ y 47 en vez de 48 para $M=30$); los 16 tipos siguen siendo estrictamente mejores (c).

Ninguno baja el total mínimo de su casilla: quedan $25$ para $(3,4)$ (exacto, nik190799), $40$ para $(4,4)$ y $65$ para $(4,5)$ (rolottr). Y **ninguno mejora ninguna cota de $n(k)$** en mis cálculos: el Resultado 1 no los usa.

### Resultado 3 (d y c: lo que no salió)

Un programa (`dp2.c`) aplica las reglas 1–4 a todas las casillas $(a,b)$ con $a,b\le20$ y guarda, para cada una, una lista recortada de tipos no dominados. Con los bloques públicos y los 16 pares nuevos, la mejor de dos ejecuciones devuelve exactamente las cotas públicas para $k=5,\dots,14$, $16$, $17$ y $20$ ($102$, $294$, $842$, $2176$, $4802$, $15606$, $45562$, $96040$, $321002$, $815134$, $6\,400\,000$, $16\,443\,166$, $270\,608\,040$); para $k=15$ y $18$ da $2\cdot51\cdot7^5=1\,714\,314$ y $2\cdot3\cdot7^8=34\,588\,806$, que son $2m(k)$ con las cotas de Abbott–Moser (no comprobé si la tabla de Aglave et al. trae valores menores); y solo baja $k=19$. Como recorta las listas (150 a 170 tipos por casilla), **no prueba** que las reglas no den más; de hecho dos ejecuciones con recortes distintos dieron $118\,060\,850$ y $118\,393\,397$ para $k=19$, y $16\,446\,766$ y $16\,443\,166$ para $k=17$ (c).

Búsquedas sin éxito, para que nadie las repita a ciegas: (i) la búsqueda local no encontró $(4,5)$-pares de tipos $(33,31)$ ni $(34,30)$ en 14 colores (2 y 12 millones de pasos), ni tipos por debajo de $(22,60)$, $(23,56)$ con $M\le24$; (ii) no encontró $(3,6)$-pares que den $n(6)<294$ (hacen falta, por ejemplo, tipos $(13,\le62)$, $(14,\le48)$ o $(15,\le34)$; un recocido sobre el lado de los tríos y un barrido de familias cíclicas en $\mathbb Z_q$, $q\le13$, quedaron lejos: el mejor cíclico fue $(13,117)$); (iii) una búsqueda de sustituciones completas con par exterior no uniforme (colores que valen por $F$, por el triángulo, por pares $(2,1)$, $(4,4)$, $(5,5)$, etc.) volvió a dar $102$ para $k=5$, $294$ para $k=6$ y nada por debajo de $886$ para $k=7$ (la cota es $842$). Nada de esto es una prueba de imposibilidad.

**Lo nuevo es** (1) el número $n(19)\le118\,060\,850$ y el árbol de composición de la tabla, que no encontré publicados; (2) los 16 ficheros de pares del Resultado 2. **No es nuevo:** las reglas 1–4 (Abbott–Moser, Abbott–Hanson, Hanson–MacGillivray–Toft, Zhu, Plasma AI, nik190799), los bloques $F$, $H$, $F^2$, el tipo $(33,32)$ (rolottr), la forma del último paso (rolottr), ni ninguna de las demás cotas citadas. El Resultado 1 es, por tanto, una mejor combinación de piezas ajenas; cualquiera con esas piezas puede comprobarlo a mano con la tabla.

## 4. Pruebas de los lemas

Todo es (a) elemental. En cada regla los pares que se combinan usan conjuntos de colores disjuntos, y $\mathcal F\vee\mathcal G=\{f\cup g\}$.

**Lema 0.** Dar a los vértices de $K_{M,N}$ los conjuntos de $A$ y $B$ como listas. Si hubiera una coloración propia, pintar de rojo los colores usados en el lado $A$ y de azul el resto. Ningún conjunto de $A$ es todo azul (su vértice usa un color rojo) y ningún conjunto de $B$ es todo rojo (su vértice usa un color no usado enfrente). Contradicción. $\square$

**Imagen especular.** Intercambiar $A$ con $B$ y azul con rojo convierte un $(a,b)$-par de tipo $(M,N)$ en un $(b,a)$-par de tipo $(N,M)$.

**Regla 1 (OR).** De un $(a,b_1)$-par $(A_1,B_1)$ y un $(a,b_2)$-par $(A_2,B_2)$ sale el $(a,b_1+b_2)$-par $(A_1\cup A_2,\ B_1\vee B_2)$, de tipo $(M_1+M_2,\ N_1N_2)$. *Prueba:* si ni $A_1$ ni $A_2$ tienen un conjunto todo azul, $B_1$ y $B_2$ tienen cada uno un conjunto todo rojo, y su unión está en $B_1\vee B_2$. $\square$ **AND** es su imagen especular: tipo $(M_1M_2,\ N_1+N_2)$ y tamaños $(a_1+a_2,\ b)$.

**Regla 2.** De un $(a_0,b_0)$-par $(A_0,B_0)$, un $(a-a_0,b)$-par $(A_1,B_1)$ y un $(a,b-b_0)$-par $(A_2,B_2)$ sale el $(a,b)$-par $\bigl((A_0\vee A_1)\cup A_2,\ (B_0\vee B_2)\cup B_1\bigr)$, de tipo $(M_0M_1+M_2,\ N_0N_2+N_1)$. *Prueba:* si $A_2$ no tiene conjunto todo azul ni $B_1$ todo rojo, entonces $B_2$ tiene uno todo rojo y $A_1$ uno todo azul; $(A_0,B_0)$ da un conjunto todo azul de $A_0$, que se une al de $A_1$, o uno todo rojo de $B_0$, que se une al de $B_2$. $\square$

**Regla 3.** De un $(r,t)$-par exterior $(P,Q)$ y un $(a,b)$-par interior de tipo $(M,N)$ sale un $(ra,tb)$-par de tipo $(|P|M^r,\ |Q|N^t)$: se sustituye cada color $i$ del exterior por una copia $(A^i,B^i)$ del interior, y cada $p\in P$ por todas las uniones de un conjunto de $A^i$ por cada $i\in p$ (igual para $Q$ con los $B^i$). *Prueba:* dada una pintura, llamar azul a $i$ si $A^i$ tiene un conjunto todo azul y rojo si no (entonces $B^i$ tiene uno todo rojo). El par exterior da un $p$ todo azul o un $q$ todo rojo, y las uniones correspondientes terminan. $\square$

**Regla 4** (Hanson–MacGillivray–Toft). De un $(k-2,k-2)$-par de tipo $(M,N)$ sale un $(k,k)$-par de tipo $(kM+2^{k-1},\ kN+2^{k-1})$: se añaden $k$ parejas nuevas $\{x_i,y_i\}$, cada conjunto viejo se une a cada pareja, y se añaden a $A$ las transversales con un número par de $y_i$ y a $B$ las impares si $k$ es par y las pares si $k$ es impar. *Prueba:* supóngase un conjunto viejo de $A$ todo azul (el otro caso es simétrico). Si alguna pareja es toda azul, hemos terminado. Si alguna es toda roja y ninguna toda azul, hay transversales todas rojas de ambas paridades. Si cada pareja tiene un color de cada clase, la transversal azul $T$ está en $A$ si es par; si es impar, su complementaria roja tiene la paridad de $k-1$ y está en $B$. $\square$

**Resultado 1.** Los seis pasos de la tabla son aplicaciones de las reglas 1, 2, 3 y 4 con los tamaños indicados: en el paso 6, $(a_0,b_0)=(9,9)$, $X$ es un $(19-9,\,19)$-par y su imagen especular un $(19,\,19-9)$-par. El Lema 0 da la cota. $\square$

## 5. Método y comprobaciones

1. **Tres comprobadores escritos por separado** para cada fichero de pares (formato: una línea `q a b M N` y luego los $M+N$ conjuntos): `check1.py` recorre las $2^q$ pinturas una a una; `check2.c` calcula con una transformada de clausura qué conjuntos de colores contienen un conjunto de $A$ o de $B$ y compara; `check3.py` no usa el Lema 0: busca por retroceso exhaustivo una coloración propia de $K_{M,N}$ con esas listas. Los 16 pares del Resultado 2, el par $(33,32)$, $F$ y $H$ pasan los tres.
2. **Controles negativos:** en cada uno de esos pares, quitar cualquier conjunto deja una pintura sin cubrir (`check2 --neg` en todos; `check1.py --neg` además en $H$ y en el par $(33,32)$) y, para el par $(33,32)$, `check3.py --neg` encuentra una coloración propia tras quitar cualquier vértice (65 de 65).
3. **Árbol de $n(19)$:** `verify_tree.py` lee el árbol que imprime el optimizador y recalcula cada paso en enteros exactos con código independiente de `dp2.c`. Antes ejecuta cada regla a nivel de conjuntos sobre pares pequeños (12 casos, entre ellos la regla 3 con exterior $(1,2)$ y la regla 4 sobre $F$, que da $H$) y comprueba todas las pinturas; dos construcciones dañadas a propósito son rechazadas.
4. **La misma forma en pequeño:** `mini_n19.py` aplica exactamente los pasos 1–6 con bloques diminutos ($F$ en el papel de $F^2$, un $(2,1)$-par en el de $W$ y un solo color en el de $H$) y obtiene un $(5,5)$-par de tipo $(95,95)$ en 27 colores; `check2` recorre sus $2^{27}$ pinturas y lo acepta, y rechaza la versión con un conjunto menos (32165 pinturas sin cubrir).
5. **A mano:** rehice la aritmética de la tabla del Resultado 1 sin programa.
6. **Lo que no se comprobó pintura a pintura:** el $(19,19)$-par completo (118 millones de conjuntos, 309 colores) ni $F^2$ (49 colores). Su validez descansa en las pruebas de la sección 4.
7. **Novedad:** antes de escribir volví a leer el sitio, MathMining y los dos repositorios (sin cambios desde el 24-12-2026) y busqué los dos números en GitHub.

## 6. Qué queda abierto

Todo lo importante: $n(k)$ para $k\ge4$ (con $33\le n(4)\le40$ y una prepublicación que afirma $n(4)=40$), si $n(5)<102$, si $n(6)<294$, y el orden de crecimiento. La cota de $n(19)$ no pretende ser óptima ni siquiera dentro de las reglas 1–4. Sería más útil un $(5,5)$-par de total $\le101$ o un $(3,6)$-par de los tipos indicados en el Resultado 3.

## 7. Reproducir

```
cc -O2 -o check2 codigo/check2.c
for f in datos/pares/*.txt; do python3 codigo/check1.py $f; ./check2 $f --neg; python3 codigo/check3.py $f; done
python3 codigo/verify_tree.py codigo/prim.txt datos/arbol_n19.txt        # última línea: tree OK ... total 118060850
python3 codigo/mini_n19.py mini.txt && ./check2 mini.txt                   # (ejecutar desde codigo/) VALID, 2^27 pinturas
cc -O3 -o dp2 codigo/dp2.c -lm
FOC=1.5 ./dp2 19 codigo/prim.txt 150 19                                    # unos 6 minutos de CPU; imprime la tabla y el árbol de k=19
cc -O3 -o ls2 codigo/ls.c
./ls2 14 4 5 32 35 1032 3000000 0 salida                                   # búsqueda local: q a b M N semilla pasos 0 prefijo
```

`datos/dp2_k19_foc1.5_cap150_prim.log` es la salida de esa orden. Los dos registros de $k\le20$ en `datos/` se hicieron con `datos/prim_usado_en_los_logs.txt`, que contiene además una línea `6 6 147 147 w66`, un tipo que no materialicé; ningún árbol citado aquí lo usa (`verify_tree.py` lista las primitivas usadas en el de $n(19)$: solo $F$ y el par $(33,32)$).

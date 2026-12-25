# Erdős problems: code and data behind my submissions

Code, data and certificates for the partial results I submit to [Erdős Problem a Day](https://erdosproblemaday.com/submit) for the [MathMining](https://mathmining.xyz/) ranking. Each folder `erdosN/` is one submission on problem N:

- `cuerpo_envio.md`: the write-up exactly as submitted (in Spanish). The paths `codigo/…` and `datos/…` it cites are relative to the same folder.
- `codigo/`: the search programs and the independent checkers (C and Python).
- `datos/`: results, run logs, witnesses and certificates. Read the `.gz` files with `gzip -dc`.
- `herramientas.txt` and `enlaces.txt`: the "tools" and "links" fields of the submission.

AI-assisted work (Anthropic's Claude models, through Claude Code). `herramientas.txt` and each write-up say which tool did what and what was checked, and each write-up separates what was already public from what is new.

Author: Juan Beltran.

**Model-name correction (25 Dec 2026).** The "tools" field of seven submissions names "Claude Opus 5.6", but the agents that did that work actually ran on Claude Opus 5.5: #155 (avu9n6), #357 (mj996t), #660 (wr5me3), #684 (s5b3wv), #695 (gzjtp3), #1157 (v7n6zh), #256 (8vpvr9). The `herramientas.txt` files in this repository have been corrected; the text on the site cannot be edited. Nothing else in those submissions changes.

| problem | folder | submission | result (title of the write-up, in Spanish) |
|---|---|---|---|
| [#23](https://erdosproblemaday.com/problem/23) | [`erdos23/`](erdos23/) | queued | una familia explícita con $a(5m+2)\ge m^2+1$; los blow-ups de $C_5$ no son extremales para ningún $n\equiv 2 \pmod 5$, $n\ge 12$ |
| [#33](https://erdosproblemaday.com/problem/33) | [`erdos33/`](erdos33/) | [b8n53t](https://erdosproblemaday.com/submission/b8n53t) | $a(28)=258$ y $a(29)=280$ exactos, es decir $q(N)$ exacto hasta $N=281$ (la tabla exacta pública llega a $N=258$) |
| [#40](https://erdosproblemaday.com/problem/40) | [`erdos40/`](erdos40/) | [prbthd](https://erdosproblemaday.com/submission/prbthd) | ningún conjunto débilmente de Sidon de 121 términos cumple $a_k\le k^2$; por tanto $\psi(m)=4$ para $121\le m\le 481$ |
| [#84](https://erdosproblemaday.com/problem/84) | [`erdos84/`](erdos84/) | queued | $f(19)\ge 40\,431$ y $f(20)\ge 76\,436$, con un grafo testigo explícito para cada conjunto |
| [#112](https://erdosproblemaday.com/problem/112) | [`erdos112/`](erdos112/) | queued | $k(11,3)\ge 79$ y los máximos exactos de los circulantes para $n=10$ y $n=11$ (67 y 78) |
| [#129](https://erdosproblemaday.com/problem/129) | [`erdos129/`](erdos129/) | queued | familias infinitas de valores exactos de $R(n;3,r)$ (definición literal) y las filas $n=10,11,12$ para $r$ grande |
| [#153](https://erdosproblemaday.com/problem/153) | [`erdos153/`](erdos153/) | [5qn3nd](https://erdosproblemaday.com/submission/5qn3nd) | valor exacto para conjuntos de Sidon de 14 elementos, $S_{\min}(14)=1014$ y $f(14)=338/35$ |
| [#155](https://erdosproblemaday.com/problem/155) | [`erdos155/`](erdos155/) | [avu9n6](https://erdosproblemaday.com/submission/avu9n6) | $F(N+k)-F(N)\le 8$ para $k\le 94$ y $\le 9$ para $k\le 122$, con las tablas de conjuntos de triángulos de diferencias |
| [#158](https://erdosproblemaday.com/problem/158) | [`erdos158/`](erdos158/) | [sx2k5f](https://erdosproblemaday.com/submission/sx2k5f) | $L_{2,2}(18)=75$ exacto (conjuntos $B_2[2]$ de 18 puntos), sus 3 óptimos canónicos y $77\le L_{2,2}(19)\le 88$ |
| [#159](https://erdosproblemaday.com/problem/159) | [`erdos159/`](erdos159/) | queued | primeras cotas inferiores explícitas de $R(C_4,K_m)$ para $19\le m\le 30$ |
| [#160](https://erdosproblemaday.com/problem/160) | [`erdos160/`](erdos160/) | [uyqwtm](https://erdosproblemaday.com/submission/uyqwtm) | $h(102)\le 8$, $h(130)\le 9$ y $h(155)\le 10$, es decir $M(8)\ge 102$, $M(9)\ge 130$ y $M(10)\ge155$, con coloraciones explícitas |
| [#161](https://erdosproblemaday.com/problem/161) | [`erdos161/`](erdos161/) | queued | la función $F^{(t)}(t+3,\alpha)$ para todo $t$, y la función completa para $t\ge4$, $n\le11$ |
| [#162](https://erdosproblemaday.com/problem/162) | [`erdos162/`](erdos162/) | queued | $F(n,\alpha)\ge 1+\big\lfloor(\lfloor\log_2 n\rfloor+1)/\gamma(\alpha)\big\rfloor$ con $\gamma(\alpha)=1-\sqrt\alpha+\sqrt{1-\alpha}$, con un lema de cadenas que es óptimo |
| [#236](https://erdosproblemaday.com/problem/236) | [`erdos236/`](erdos236/) | [bjmgbf](https://erdosproblemaday.com/submission/bjmgbf) | $f(n)$ para todo $n\le10^{12}$: máximo 25, y los menores $n$ con $f(n)=23,24,25$ |
| [#241](https://erdosproblemaday.com/problem/241) | [`erdos241/`](erdos241/) | queued | cotas nuevas para el diámetro mínimo de un conjunto $B_3$ de $k$ elementos, $k=29,\dots,48$, con testigos explícitos |
| [#256](https://erdosproblemaday.com/problem/256) | [`erdos256/`](erdos256/) | [8vpvr9](https://erdosproblemaday.com/submission/8vpvr9) | el valor exacto de $f(6)$ y su único minimizador |
| [#271](https://erdosproblemaday.com/problem/271) | [`erdos271/`](erdos271/) | queued | la sucesión de Stanley $S(0,4)$ certificada hasta $a_{3\,500\,000}$, con una ráfaga y un salto récord nuevos |
| [#282](https://erdosproblemaday.com/problem/282) | [`erdos282/`](erdos282/) | [n5kmpq](https://erdosproblemaday.com/submission/n5kmpq) | el algoritmo voraz impar termina para todo $7/b$ y todo $8/b$ con $b$ impar, $b\le 2\cdot10^9$ |
| [#301](https://erdosproblemaday.com/problem/301) | [`erdos301/`](erdos301/) | queued | valores exactos de $f(N)$ para $76\le N\le 100$ |
| [#311](https://erdosproblemaday.com/problem/311) | [`erdos311/`](erdos311/) | queued | $\delta(N)$ exacto para $201\le N\le 220$ (20 valores de $N$ más allá de la tabla pública, que termina en $N=200$) |
| [#317](https://erdosproblemaday.com/problem/317) | [`erdos317/`](erdos317/) | queued | $B(n)=\operatorname{mcm}(1,\dots,n)\,M(n)$ exacto para todo $n\le 172$, con un certificado por congruencias locales |
| [#322](https://erdosproblemaday.com/problem/322) | [`erdos322/`](erdos322/) | queued | Erdős #322 ($k=4$): censo exacto de las representaciones como suma de cuatro bicuadrados positivos hasta $10^{13}$ |
| [#338](https://erdosproblemaday.com/problem/338) | [`erdos338/`](erdos338/) | queued | una base de orden 3 con orden restringido 8, y bases periódicas de órdenes 4, 5 y 6 con órdenes restringidos 26, 39 y 47 |
| [#354](https://erdosproblemaday.com/problem/354) | [`erdos354/`](erdos354/) | queued | el mayor entero no representable $G(\alpha,\beta)$ en todo el cuadrado $[14,15)\times[17,18)$, y el mínimo exacto de $G$ en 91 clases de partes enteras |
| [#357](https://erdosproblemaday.com/problem/357) | [`erdos357/`](erdos357/) | [mj996t](https://erdosproblemaday.com/submission/mj996t) | $A364132(32)=89$, es decir $f(87)=f(88)=31$ y $f(89)=32$ |
| [#365](https://erdosproblemaday.com/problem/365) | [`erdos365/`](erdos365/) | queued | los $m\le 10^{19}$ con $m^2+1$ potente son exactamente cuatro (la lista OEIS A175155, «no demostrada completa», lo es hasta $10^{19}$) |
| [#376](https://erdosproblemaday.com/problem/376) | [`erdos376/`](erdos376/) | queued | mapa exacto de décadas y de desiertos hasta $10^{2000}$, un desierto récord de 31 órdenes de magnitud y la menor solución por encima de $10^{10000}$ |
| [#377](https://erdosproblemaday.com/problem/377) | [`erdos377/`](erdos377/) | queued | máximo exacto de $f(n)$ para $n\le 10^{11}$; nuevo maximizador $n=45\,775\,397\,187$ con $f(n)=1{,}19833\ldots$ |
| [#382](https://erdosproblemaday.com/problem/382) | [`erdos382/`](erdos382/) | queued | infinitos intervalos de anchura 2, sin hipótesis, a partir de la ecuación de Pell $x^2-2y^2=\pm1$ |
| [#386](https://erdosproblemaday.com/problem/386) | [`erdos386/`](erdos386/) | [qvasut](https://erdosproblemaday.com/submission/qvasut) | ninguna solución nueva con $3\le k\le 32$ y $n\le 10^{10}$ |
| [#388](https://erdosproblemaday.com/problem/388) | [`erdos388/`](erdos388/) | queued | búsqueda exhaustiva hasta producto $10^{80}$; la única igualdad entre bloques disjuntos de longitudes $\ge 4$ sigue siendo $8\cdots14=63\cdots66$ |
| [#400](https://erdosproblemaday.com/problem/400) | [`erdos400/`](erdos400/) | queued | $g_3(n)$ exacto para todo $n\le10^6$ (OEIS A400981 ampliada de $10^4$ a $10^6$) y $g_3(2^m)$ exacto para $m\le32$ |
| [#417](https://erdosproblemaday.com/problem/417) | [`erdos417/`](erdos417/) | [wbnzj7](https://erdosproblemaday.com/submission/wbnzj7) | $V'(x)$ exacto hasta $10^{10}$ y extremos exactos de $V(x)/V'(x)$ en cada década hasta $10^{10}$ |
| [#423](https://erdosproblemaday.com/problem/423) | [`erdos423/`](erdos423/) | queued | los enteros omitidos por la sucesión de Hofstadter, lista exacta de $2^{42}$ a $2^{44}$ |
| [#425](https://erdosproblemaday.com/problem/425) | [`erdos425/`](erdos425/) | queued | $F_3(n)$ exacto para $98\le n\le 120$ y $F_4(n)$ exacto para $90\le n\le 109$ |
| [#428](https://erdosproblemaday.com/problem/428) | [`erdos428/`](erdos428/) | queued | el cociente de dos testigos $R(H)$ del informe, exacto hasta $H=10^7$, y una cota inferior $R(H)\ge(e^\gamma-o(1))\log\log H/\log H$ |
| [#445](https://erdosproblemaday.com/problem/445) | [`erdos445/`](erdos445/) | [5n2vtr](https://erdosproblemaday.com/submission/5n2vtr) | el exponente explícito válido para todo primo impar baja de $0{,}822$ a $0{,}805$ |
| [#450](https://erdosproblemaday.com/problem/450) | [`erdos450/`](erdos450/) | queued | umbrales exactos $Y(\varepsilon,n)$ para $n\le 14$ y perfil exacto de la peor ventana |
| [#454](https://erdosproblemaday.com/problem/454) | [`erdos454/`](erdos454/) | [f7m54h](https://erdosproblemaday.com/submission/f7m54h) | récords exactos de $M_n=f(n)-2p_n$ para todo $n\le 2\cdot10^{10}$ (tres récords nuevos: 298, 314 y 388) |
| [#460](https://erdosproblemaday.com/problem/460) | [`erdos460/`](erdos460/) | queued | mínimos exactos de las sumas truncadas en cada bloque diádico hasta $n<2^{22}$ (suma total en las dos convenciones y parte rugosa) |
| [#461](https://erdosproblemaday.com/problem/461) | [`erdos461/`](erdos461/) | queued | mínimo exacto de $f(n,t)$ para $65\le t\le69$ ($m=32,32,32,33,33$), más allá de la tabla publicada |
| [#475](https://erdosproblemaday.com/problem/475) | [`erdos475/`](erdos475/) | queued | la conjetura de reordenación de Graham es cierta para $p=61$ |
| [#531](https://erdosproblemaday.com/problem/531) | [`erdos531/`](erdos531/) | queued | $F(4)\ge407$ y $F(5)\ge1519$ con 2-coloraciones explícitas |
| [#539](https://erdosproblemaday.com/problem/539) | [`erdos539/`](erdos539/) | [vgv34j](https://erdosproblemaday.com/submission/vgv34j) | $h(14)=11$ por búsqueda exhaustiva exacta, y los dos tipos de conjuntos de 13 elementos con 10 cocientes |
| [#568](https://erdosproblemaday.com/problem/568) | [`erdos568/`](erdos568/) | queued | censo de órdenes 6 y 7 y los menores casos en que la hipótesis está probada |
| [#576](https://erdosproblemaday.com/problem/576) | [`erdos576/`](erdos576/) | [jmc5a4](https://erdosproblemaday.com/submission/jmc5a4) | cotas inferiores explícitas nuevas para $\mathrm{ex}(n;Q_3)$ en 16 valores de $n$ entre 43 y 60 |
| [#589](https://erdosproblemaday.com/problem/589) | [`erdos589/`](erdos589/) | queued | $g(n)\ge g(\lfloor (n-1)/2\rfloor)+2$; por tanto $g(29)\ge 9$ y $g(41)\ge 10$ |
| [#596](https://erdosproblemaday.com/problem/596) | [`erdos596/`](erdos596/) | queued | Erdős #596, par $(C_4,P_4)$: testigos explícitos para cualquier número de colores, orden $\Theta(r^2)$, y $17\le N_3\le 19$ |
| [#600](https://erdosproblemaday.com/problem/600) | [`erdos600/`](erdos600/) | [2sdyr9](https://erdosproblemaday.com/submission/2sdyr9) | $e(13,3)=40$, con los cinco grafos extremales (uno es el grafo de Paley de orden 13) |
| [#629](https://erdosproblemaday.com/problem/629) | [`erdos629/`](erdos629/) | queued | $n(19)\le 118\,060\,850$ por una recomposición de bloques ya publicados, y 16 pares $(a,b)$ explícitos nuevos que no bajan ninguna otra cota |
| [#653](https://erdosproblemaday.com/problem/653) | [`erdos653/`](erdos653/) | [ahuq3b](https://erdosproblemaday.com/submission/ahuq3b) | $g(16)=13$, con una configuración exacta de 16 puntos, y $n-4\le g(n)\le n-3$ para $17\le n\le 20$ |
| [#660](https://erdosproblemaday.com/problem/660) | [`erdos660/`](erdos660/) | [wr5me3](https://erdosproblemaday.com/submission/wr5me3) | poliedros convexos explícitos con pocas distancias para $n=92,102,120,132,140,150,180$ vértices (más allá de la tabla pública, que acaba en $n=90$) |
| [#661](https://erdosproblemaday.com/problem/661) | [`erdos661/`](erdos661/) | queued | valores exactos $F(5)=F(6)=3$ y una cota inferior explícita para $F(n)$ con $n$ pequeño |
| [#663](https://erdosproblemaday.com/problem/663) | [`erdos663/`](erdos663/) | queued | $M_k(Q)$ exacto para $k=7,8,9,10$ y todo primo $Q\le113$, y nuevas filas para $k=4,5,6$ |
| [#665](https://erdosproblemaday.com/problem/665) | [`erdos665/`](erdos665/) | queued | $f(n)$ en las ventanas sin plano proyectivo: exacto en $32\le n\le 41$ y en 13 de los 18 valores de $92\le n\le 109$ |
| [#675](https://erdosproblemaday.com/problem/675) | [`erdos675/`](erdos675/) | [map8e6](https://erdosproblemaday.com/submission/map8e6) | Erdős #675 (pregunta sobre los libres de cuadrados): el menor desplazamiento $T(N)$ exacto para $289\le N\le 960$ (OEIS A401757) |
| [#681](https://erdosproblemaday.com/problem/681) | [`erdos681/`](erdos681/) | [74swvv](https://erdosproblemaday.com/submission/74swvv) | ocho excepciones nuevas entre $2\cdot10^{13}$ y $4{,}14\cdot10^{13}$, con certificado completo, y recuentos exhaustivos en tres ventanas nuevas |
| [#684](https://erdosproblemaday.com/problem/684) | [`erdos684/`](erdos684/) | [s5b3wv](https://erdosproblemaday.com/submission/s5b3wv) | $f(n)\le(3{,}6952+o(1))(\log n)^2$, mejorando la constante $24/(\pi^2-6)\approx6{,}2022$ |
| [#688](https://erdosproblemaday.com/problem/688) | [`erdos688/`](erdos688/) | [33p8j8](https://erdosproblemaday.com/submission/33p8j8) | $L(n)$ exacto para $230\le n\le 300$; el primer $n$ con $L(n)\ge 5$ es $n=239$ |
| [#693](https://erdosproblemaday.com/problem/693) | [`erdos693/`](erdos693/) | [pvtz6u](https://erdosproblemaday.com/submission/pvtz6u) | huecos máximos exactos $a_k(n)$ con una criba incremental — $k=2$ hasta $n=400\,000$, $k=3$ hasta $5000$, $k=4$ hasta $600$, $k=5$ hasta $160$ |
| [#695](https://erdosproblemaday.com/problem/695) | [`erdos695/`](erdos695/) | [gzjtp3](https://erdosproblemaday.com/submission/gzjtp3) | cadenas de primos que bajan las cotas superiores de $M_{24}$, $M_{26}$, $M_{27}$ y $M_{28}$, y primeras cotas para $M_{29}$ y $M_{30}$ |
| [#709](https://erdosproblemaday.com/problem/709) | [`erdos709/`](erdos709/) | [5vnp72](https://erdosproblemaday.com/submission/5vnp72) | $f(n)\ge 4$ para todo $n\ge 17$, y $f(n)\ge 5,6,7,8$ para todo $n\ge 54,\ 190,\ 844,\ 3654$, con configuraciones explícitas |
| [#711](https://erdosproblemaday.com/problem/711) | [`erdos711/`](erdos711/) | queued | valores exactos $M(27)=64$ y $M(28)=67$ |
| [#714](https://erdosproblemaday.com/problem/714) | [`erdos714/`](erdos714/) | [ru8q54](https://erdosproblemaday.com/submission/ru8q54) | $\mathrm{ex}(2r+4;K_{r,r})$ exacto para $r=10,11,12$, $\mathrm{ex}(23;K_{9,9})=226$ y $\mathrm{ex}(20;K_{7,7})=160$ (y confirmación independiente de once casillas de Bitmatico) |
| [#726](https://erdosproblemaday.com/problem/726) | [`erdos726/`](erdos726/) | [54phet](https://erdosproblemaday.com/submission/54phet) | extremos exactos de $2S(n)/H(n)$ en cada década hasta $10^{10}$, y dos lemas elementales sobre $S(n)-\tfrac12H(n)$ |
| [#817](https://erdosproblemaday.com/problem/817) | [`erdos817/`](erdos817/) | [d6er4f](https://erdosproblemaday.com/submission/d6er4f) | primeros valores exactos de $g_k(n)$ para $6\le k\le 16$ (68 valores no triviales) |
| [#826](https://erdosproblemaday.com/problem/826) | [`erdos826/`](erdos826/) | queued | lista completa de los $n\le10^{12}$ con $\tau(n+k)\le3k$ para todo $k\ge1$ |
| [#828](https://erdosproblemaday.com/problem/828) | [`erdos828/`](erdos828/) | [337fn5](https://erdosproblemaday.com/submission/337fn5) | todos los $n$ con $\phi(n)\mid n+a$ y $\omega(n)\le7$, para cada $1\le a\le100$ |
| [#831](https://erdosproblemaday.com/problem/831) | [`erdos831/`](erdos831/) | queued | $h(10)\le 23$, $h(11)\le 37$, $h(12)\le 42$, $h(13)\le 62$, $h(14)\le 68$, $h(15)\le 95$ y $h(16)\le 102$, con una configuración base nueva de 10 puntos en la hipérbola $xy=1$ |
| [#864](https://erdosproblemaday.com/problem/864) | [`erdos864/`](erdos864/) | [xa63rk](https://erdosproblemaday.com/submission/xa63rk) | $F(N)$ exacto para $159\le N\le169$, con $F(168)=20$ y $F(169)=21$ |
| [#879](https://erdosproblemaday.com/problem/879) | [`erdos879/`](erdos879/) | [dgf5k9](https://erdosproblemaday.com/submission/dgf5k9) | valores exactos certificados de $G(n)$ hasta $10^{11}$, tabla completa hasta $10^7$ y umbral explícito del teorema de estructura |
| [#891](https://erdosproblemaday.com/problem/891) | [`erdos891/`](erdos891/) | queued | todos los comienzos malos hasta $10^{30}$ para $k=5,\dots,10$ (primeros datos para $k=9,10$; $k=8$ de $10^{18}$ a $10^{30}$) |
| [#902](https://erdosproblemaday.com/problem/902) | [`erdos902/`](erdos902/) | queued | ningún torneo con $S_4$ y a lo sumo 66 vértices tiene un automorfismo formado por dos ciclos iguales, con o sin un punto fijo |
| [#913](https://erdosproblemaday.com/problem/913) | [`erdos913/`](erdos913/) | queued | censo exacto hasta $10^{18}$ de los $n$ con todos los exponentes de $n(n+1)$ distintos |
| [#930](https://erdosproblemaday.com/problem/930) | [`erdos930/`](erdos930/) | queued | familias de $r$ intervalos disjuntos largos con producto cuadrado; $k(8)\ge 15$, y $k(r)\ge 16$ para $9\le r\le 15$ y $r=17,18$ |
| [#934](https://erdosproblemaday.com/problem/934) | [`erdos934/`](erdos934/) | queued | cotas inferiores nuevas cuando $\Delta-1$ no es potencia de primo: $h_3(7)\ge 287$, $h_4(7)\ge 1117$, $h_3(11)\ge 1067$ |
| [#940](https://erdosproblemaday.com/problem/940) | [`erdos940/`](erdos940/) | queued | los enteros que no son suma de a lo sumo $r$ números $r$-llenos, completos hasta $4\cdot10^{10}$ para $r=5$ y $r=6$ |
| [#959](https://erdosproblemaday.com/problem/959) | [`erdos959/`](erdos959/) | queued | valores exactos del salto máximo $M(n)$ entre las dos multiplicidades mayores, para $4\le n\le 12$ |
| [#976](https://erdosproblemaday.com/problem/976) | [`erdos976/`](erdos976/) | queued | $F_f(n)$ exacto hasta $n=10^9$ para $x^2+1$, $x^2+x+1$, $x^2+2$ y $x^3+2$, y hasta $10^7$ para $x^4+1$, con las constantes óptimas $\min F_f(n)/n^d$ en cada década |
| [#979](https://erdosproblemaday.com/problem/979) | [`erdos979/`](erdos979/) | queued | $\limsup F_k(n)\ge 2$ para $k=4,5,6,7,8$ con un lema elemental de relleno (sin Green–Tao–Ziegler) |
| [#1065](https://erdosproblemaday.com/problem/1065) | [`erdos1065/`](erdos1065/) | queued | recuentos exactos de $\mathcal A_1$ y $\mathcal A_2$ en seis ventanas $(10^k,\,10^k+10^9]$, $k=13,\dots,18$ |
| [#1072](https://erdosproblemaday.com/problem/1072) | [`erdos1072/`](erdos1072/) | queued | $f(p)$ exacto para todo primo $p\le3\cdot10^7$ |
| [#1085](https://erdosproblemaday.com/problem/1085) | [`erdos1085/`](erdos1085/) | queued | valores exactos $f_3(8)=18$, $f_3(9)=22$, $f_3(10)=27$ y $f_3(11)=31$ |
| [#1086](https://erdosproblemaday.com/problem/1086) | [`erdos1086/`](erdos1086/) | queued | cotas inferiores explícitas de $g(n)$ para $17\le n\le 30$ y máximos exactos sobre todos los subconjuntos de las rejillas $5\times5$ y $5\times6$ |
| [#1088](https://erdosproblemaday.com/problem/1088) | [`erdos1088/`](erdos1088/) | queued | primeras cotas inferiores explícitas en el plano para cinco, seis y siete puntos: $f_2(5)\ge 25$, $f_2(6)\ge 38$, $f_2(7)\ge 62$ |
| [#1100](https://erdosproblemaday.com/problem/1100) | [`erdos1100/`](erdos1100/) | queued | Erdős #1100 (iii): nuevas cotas inferiores $g(14)\ge 1020$, $g(15)\ge 1622$, $g(16)\ge 2638$, $g(17)\ge 4166$, con certificados de pesos enteros |
| [#1104](https://erdosproblemaday.com/problem/1104) | [`erdos1104/`](erdos1104/) | [eqz2r9](https://erdosproblemaday.com/submission/eqz2r9) | $f(42)=6$, $h_3(7)\ge 43$ y $h_3(8)\ge 54$ con un lema de Ramsey de una línea |
| [#1107](https://erdosproblemaday.com/problem/1107) | [`erdos1107/`](erdos1107/) | queued | para $r=3$ no hay más excepciones hasta $10^{13}$, y para $r=4$ no las hay hasta $10^{12}$ |
| [#1108](https://erdosproblemaday.com/problem/1108) | [`erdos1108/`](erdos1108/) | queued | Erdős #1108 (ii): los números potentes que son suma de factoriales distintos, búsqueda exhaustiva hasta $33!$ |
| [#1109](https://erdosproblemaday.com/problem/1109) | [`erdos1109/`](erdos1109/) | [qtekna](https://erdosproblemaday.com/submission/qtekna) | valores exactos $a(68)=3311$, $a(69)=3335$, $a(70)=3359$, $a(71)=3543$ y $a(72)=3623$ de OEIS A392165 |
| [#1143](https://erdosproblemaday.com/problem/1143) | [`erdos1143/`](erdos1143/) | [zte5xf](https://erdosproblemaday.com/submission/zte5xf) | filas $u=9,\dots,25$ de la tabla exacta de $F_L(2,3,\dots,p_u)$ (todos los primos menores que 100) |
| [#1157](https://erdosproblemaday.com/problem/1157) | [`erdos1157/`](erdos1157/) | [v7n6zh](https://erdosproblemaday.com/submission/v7n6zh) | valores exactos que cierran los siete intervalos abiertos de la tabla 4-uniforme pública, y valores nuevos más allá |
| [#1178](https://erdosproblemaday.com/problem/1178) | [`erdos1178/`](erdos1178/) | [m27szd](https://erdosproblemaday.com/submission/m27szd) | cotas inferiores nuevas para $f_3(n;7,4)$: $M(29)\ge54$ y $M(30)\ge58$ |
| [#1186](https://erdosproblemaday.com/problem/1186) | [`erdos1186/`](erdos1186/) | [9bwr56](https://erdosproblemaday.com/submission/9bwr56) | $A(n;4)$ exacto hasta $n=64$ (nuevos: $n=44,45,46$ y $50\le n\le64$), mínimo de progresiones aritméticas monocromáticas de 4 términos |
| [#1191](https://erdosproblemaday.com/problem/1191) | [`erdos1191/`](erdos1191/) | [hsaqfx](https://erdosproblemaday.com/submission/hsaqfx) | valores exactos $\rho_{30},\rho_{31},\rho_{32}$ del perfil cuadrático de reglas de Golomb (y confirmación independiente de $\rho_{28},\rho_{29}$) |
| [#1194](https://erdosproblemaday.com/problem/1194) | [`erdos1194/`](erdos1194/) | queued | $R_{66}=403/33$ y $R_N=99/8$ para $67\le N\le71$, los seis primeros valores del cociente mínimo simultáneo más allá de la tabla pública, y $R_{72}>99/8$ |

# Erdős #1175: en ZFC, $\lambda=\kappa$ no sirve para ningún cardinal sucesor $\kappa$, y el menor $\lambda$ que sirva, si existe, es un sucesor $\ge\kappa^+$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1175 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Es una cota inferior, demostrada en ZFC, para los posibles testigos $\lambda$ cuando $\kappa$ es sucesor. **No** decide si existe algún testigo. El teorema 1, el corolario 2 (en su parte $\lambda\le\kappa$) y la proposición 3 están formalizados en Lean 4 con Mathlib, sin `sorry` y solo con los tres axiomas estándar.

## 1. Enunciado y notación

Sea $\kappa$ un cardinal no numerable. Erdős pregunta si existe un cardinal $\lambda$ tal que todo grafo con $\chi(G)=\lambda$ contiene un subgrafo sin triángulos con $\chi(H)=\kappa$. Las dos igualdades son exactas. «Subgrafo» significa, como en Formal Conjectures, que se pueden borrar vértices y aristas.

Llamo $W(\kappa)$ a la clase de los **testigos**: los cardinales $\lambda$ que cumplen esa propiedad. Un **no-testigo** es un $\lambda$ para el que existe un grafo $G$ con $\chi(G)=\lambda$ sin ningún subgrafo sin triángulos de número cromático $\kappa$. El problema pregunta si $W(\kappa)\neq\emptyset$ para todo $\kappa>\aleph_0$.

En todo el texto, $\theta$ es un cardinal infinito y $\theta^+$ es su sucesor. Para una sucesión $t$ escribo $\ell(t)=\operatorname{dom}(t)$, que es un ordinal, y $s\sqsubset t$ si $s$ es un segmento inicial propio de $t$.

## 2. Qué se sabía (búsqueda del 27-12-2026, 01:30–02:10 CET; repetida a las 02:19 CET, justo antes de entregar)

- **Komjáth y Shelah** (J. Symbolic Logic 53, 1988): es consistente con CH que haya un grafo sobre $\omega_1$ con $\chi=\aleph_1$ cuyos subgrafos sin triángulos son todos de número cromático numerable. Es la nota de Formal Conjectures: el par $\lambda=\kappa=\aleph_1$ falla consistentemente.
- **Land** (06-09-2026, repositorio `beetree/math_erdos_740`, para #740) lo demuestra **en ZFC**, con formalización en Lean. Su grafo es el de comparabilidad del árbol de sucesiones inyectivas de longitud numerable con valores en $\mathbb N$ y rango coinfinito. Ying Chen (07-12-2026, `yingchen066/erdos-740-lean`) y open-math-agents (`proofs/Erdos1175.erdos_1175.variants.aleph_one.lean`) dan formalizaciones independientes, y la segunda refuta la variante `aleph_one` de #1175. El árbol de sucesiones no es de Land: como él mismo indica, aparece con la misma definición en Bowler y Pitz (Electron. J. Combin. 32(1), 2025, P1.23), que prueban número cromático no numerable para un grafo más disperso sobre él. Eriksson (14-12-2026) da otra construcción, con un número cromático no numerable que no precisa. **Ninguna trata cardinales sucesores mayores que $\aleph_1$.**
- **Informe del sitio** (/report/1175, 28-07-2026): la jerarquía para hospedadores sin $K_q$, $\chi(G)\le\beth_{q-3}(\kappa)$; el lema de la clique (si $G\supseteq K_\kappa$, hay un subgrafo sin triángulos con $\chi=\kappa$); y la reducción del caso de clique finita a la interpolación sin triángulos.
- **DotCSV** (/submission/rrzjvv, 18-12-2026, PARTIAL): a partir de un medible, un modelo con CH donde $\aleph_2\in W(\aleph_1)$ (el sitio comprobó esta etapa). Afirma también, sin que el sitio lo haya comprobado, un modelo con $(2^{<\kappa})^+\in W(\kappa)$ para todo $\kappa$. Usando a Land, señala que $\aleph_2$ es óptimo para $\aleph_1$ en su modelo.
- **No encontré** ningún enunciado para sucesores $\kappa>\aleph_1$, ni la observación de la proposición 3. Busqué en GitHub (repositorios y código: «1175», «Erdos1175», «triangle-free» junto a «successor cardinal» o «injective sequences»), en los issues de `teorth/erdosproblems`, en la wiki de `plasma-ai/erdos` (#1175 figura abierto, sin reclamaciones y con la sección «Progress» vacía; la página de #740 dice que el teorema de Chen no resuelve #1175), en los README de los repositorios de Land, Chen y Eriksson, en los envíos de este sitio (para #1175 solo está el de DotCSV, también a las 02:19 CET) y en la web. No leí erdosproblems.com.

## 3. Resultados

**Teorema 1 (a).** Sea $T_\theta$ el conjunto de las sucesiones inyectivas $t:\alpha\to\theta$ con $\alpha<\theta^+$, y sea $G_\theta$ su grafo de comparabilidad ($s\sim t$ si $s\sqsubset t$ o $t\sqsubset s$). Entonces:
1. $\chi(G_\theta)=\theta^+$;
2. todo subgrafo sin triángulos $H\subseteq G_\theta$ cumple $\chi(H)\le\theta$.

**Complemento (b).** La cota $\theta$ se alcanza. De hecho, los números cromáticos de los subgrafos sin triángulos de $G_\theta$ son exactamente los cardinales $\le\theta$. Además $G_\theta$ no contiene $K_{\theta^+}$ y $|T_\theta|=2^\theta$.

**Corolario 2 (a).** Sea $\kappa=\theta^+$. Ningún $\lambda\le\kappa$ es testigo. En particular el par $\lambda=\kappa$ falla en ZFC para **todo** cardinal sucesor, no solo para $\aleph_1$. En la variante «umbral» de Formal Conjectures (`threshold_formulation`, con $\mu\le\chi(G)$), ningún $\mu\le\kappa$ sirve.

**Proposición 3 (a).** Sea $\kappa$ sucesor y sea $\lambda>\kappa$ un cardinal límite. Si los no-testigos son cofinales en $\lambda$, entonces $\lambda$ es un no-testigo. En consecuencia, si $W(\kappa)\neq\emptyset$, su mínimo es un **cardinal sucesor** $\ge\kappa^+$.

**Observación 4 (b, y c para la segunda frase).** En el modelo de una etapa de DotCSV, que el sitio comprobó, $\min W(\aleph_1)=\aleph_2$; esto ya lo dijo DotCSV. Si su modelo para todo $\kappa$ fuera correcto, en él se tendría $\min W(\rho^+)=\rho^{++}$ para los cardinales $\rho=\rho_i$ de su iteración, donde $2^{\rho}=\rho^+$. Con el corolario 2, la cota $\kappa^+$ sería entonces exacta para esos $\kappa$.

**Lo nuevo es** el enunciado para todo cardinal sucesor: el corolario 2 para $\kappa>\aleph_1$, que da en ZFC el fallo de $\lambda=\kappa$ (antes solo se sabía para $\aleph_1$), y la proposición 3, que no encontré escrita en ningún sitio. También es nueva la formalización en Lean del teorema 1 para $\theta$ arbitrario, y la de la proposición 3. La técnica **no** es nueva: la prueba del teorema 1 es la de Land, con $\mathbb N$ sustituido por $\theta$ y los ordinales numerables por los ordinales menores que $\theta^+$. Lo digo para que se valore como lo que es, una generalización directa. Hay una diferencia pequeña. El vecino que se elige debajo de cada vértice puede ser **cualquiera**, no hace falta el más corto. Chen ya lo hacía así en Lean. El modelo de DotCSV y la optimalidad para $\aleph_1$ (observación 4) son de DotCSV, no míos.

## 4. Pruebas

**Teorema 1.1.** *Cota superior.* Si $s\neq t$ tienen la misma longitud, no son comparables. Así que $t\mapsto\ell(t)\in\theta^+$ es una coloración propia, y $\chi(G_\theta)\le\theta^+$.

*Cota inferior.* Supongamos que $c:T_\theta\to\theta$ es una coloración propia. Basta tomar $\theta$ colores, porque cualquier conjunto de $\le\theta$ colores se inyecta en $\theta$. Por recursión en $i<\theta^+$ defino $f(i)=c(f\restriction i)$ si $f\restriction i\in T_\theta$, y $f(i)=0$ si no. Pruebo por inducción en $i$ la propiedad $P(i)$: $f\restriction i$ es inyectiva. Como $i<\theta^+$, $P(i)$ equivale a $f\restriction i\in T_\theta$. $P(0)$ es trivial. Si $i$ es límite y $j<k<i$, entonces $k+1<i$ y $P(k+1)$ da $f(j)\neq f(k)$. Si $i=k+1$, la hipótesis $P(k)$ da la inyectividad en $k$, y falta ver que $f(j)\neq f(k)$ para $j<k$. Por $P(j)$ y $P(k)$, los vértices $f\restriction j\sqsubset f\restriction k$ están en $T_\theta$, así que $f(j)=c(f\restriction j)$ y $f(k)=c(f\restriction k)$. Además son adyacentes, luego $f(j)\neq f(k)$. Por tanto $f:\theta^+\to\theta$ es inyectiva, lo que es imposible porque $\theta^+>\theta$. Así $\chi(G_\theta)>\theta$, y como no hay cardinales entre $\theta$ y $\theta^+$, $\chi(G_\theta)=\theta^+$. $\square$

**Teorema 1.2.** Sea $H\subseteq G_\theta$ sin triángulos. Para cada vértice $t$ de $H$ que tenga algún $H$-vecino $s\sqsubset t$, elijo uno, $w_t$ (con el axioma de elección), y pongo $d(t)=t(\ell(w_t))$. Está definido porque $\ell(w_t)<\ell(t)$. Si $t$ no tiene $H$-vecino debajo, pongo $d(t)=*$. Así $d$ toma valores en $\theta\cup\{*\}$, que tiene cardinal $\theta$ porque $\theta$ es infinito.

Sea $st$ una arista de $H$. Las aristas de $G_\theta$ unen vértices comparables, así que puedo suponer $s\sqsubset t$. Entonces $t$ tiene un $H$-vecino debajo (el propio $s$) y $d(t)\in\theta$. Si $d(s)=*$, los colores difieren. Si no, $w_s\sqsubset s\sqsubset t$, luego $\ell(w_s)<\ell(s)$ y $d(s)=s(\ell(w_s))=t(\ell(w_s))$. Si fuera $d(s)=d(t)$, tendríamos $t(\ell(w_s))=t(\ell(w_t))$. Como $t$ es inyectiva, $\ell(w_s)=\ell(w_t)$. Los dos son segmentos iniciales de $t$ (porque $w_s\sqsubset s\sqsubset t$), así que $w_s=w_t=:w$. Pero $ws$, $wt$ y $st$ son aristas de $H$, y $w,s,t$ son distintos porque $\ell(w)<\ell(s)<\ell(t)$. Eso es un triángulo en $H$, contradicción. Por tanto $d$ es propia y $\chi(H)\le\theta$. El caso $w_t=s$ queda cubierto, porque daría $\ell(w_s)=\ell(s)$, que es imposible. $\square$

**Complemento.** Los segmentos iniciales $\mathrm{id}_\theta\restriction\alpha$, con $\alpha<\theta$, forman una cadena de tamaño $\theta$, es decir, una $K_\theta$. Por el teorema de Erdős–Rado (J. London Math. Soc. 35, 1960), para cada cardinal infinito $\mu\le\theta$ hay un grafo sin triángulos con $\mu$ vértices y $\chi=\mu$, y se puede colocar dentro de esa $K_\theta$ (b). Los valores finitos los dan los grafos de Mycielski. Una $K_{\theta^+}$ sería una cadena de tamaño $\theta^+$, y su unión daría una inyección de $\theta^+$ en $\theta$. Finalmente, $|T_\theta|\le\theta^+\cdot\theta^\theta=2^\theta$, y las biyecciones de $\theta$ en $\theta$ ya son $2^\theta$ (a).

**Corolario 2.** Si $\lambda<\kappa$, el grafo completo $K_\lambda$ tiene $\chi=\lambda$, y todos sus subgrafos tienen $\chi\le\lambda<\kappa$. Para $\lambda=\kappa=\theta^+$ sirve $G_\theta$. En la variante umbral, $G_\theta$ tiene $\chi=\kappa\ge\mu$. $\square$

**Proposición 3.** Sea $\kappa=\theta^+$ y sea $N\subseteq[\kappa,\lambda)$ un conjunto de no-testigos cofinal en $\lambda$. Para cada $\mu\in N$ elijo un $G_\mu$ que lo atestigua, y llamo $G$ a su unión disjunta, sin aristas entre componentes. Entonces $\chi(G)=\sup N=\lambda$: cada componente se colorea con $\mu<\lambda$ colores tomados de $\lambda$, y $\chi(G)\ge\mu$ para todo $\mu\in N$. Un subgrafo sin triángulos $H\subseteq G$ es la unión disjunta de los $H_\mu=H\cap G_\mu$, que tampoco tienen triángulos, y $\chi(H)=\sup_\mu\chi(H_\mu)$. Ningún $\chi(H_\mu)$ vale $\kappa$. Si alguno es $>\kappa$, entonces $\chi(H)>\kappa$. Si no, todos son $<\kappa$, es decir $\le\theta$, porque $\kappa$ es sucesor, y entonces $\chi(H)\le\theta$. En los dos casos $\chi(H)\neq\kappa$, así que $\lambda$ es un no-testigo.

Si $\lambda_0=\min W(\kappa)$ existe, el corolario 2 da $\lambda_0\ge\kappa^+$. Si $\lambda_0$ fuera límite, todos los cardinales de $[\kappa,\lambda_0)$ serían no-testigos y cofinales en $\lambda_0$, y $\lambda_0$ también sería un no-testigo, contradicción. $\square$

El argumento usa que $\kappa$ es sucesor. Para $\kappa$ límite, el supremo de valores $<\kappa$ puede ser $\kappa$, y la proposición no se aplica.

## 5. Método y comprobaciones

- **Lean** (`codigo/Erdos1175Succ.lean`). Lean v4.36.0 con Mathlib en la revisión `fc4f59e5…`, la del proyecto de Formal Conjectures. El fichero solo importa `Mathlib`. La definición `chromaticCardinal` está copiada literalmente de `FormalConjecturesForMathlib/…/Coloring/Vertex.lean`, con el mismo universo para vértices y colores. `IsWitness κ λ` es literalmente el cuerpo de `Erdos1175.erdos_1175` con $\kappa$ fijo y $\mu=\lambda$. El fichero demuestra cinco resultados:
  - `diag_succ` (teorema 1): para todo $\theta\ge\aleph_0$ hay un grafo con `chromaticCardinal = Order.succ θ` cuyos subgrafos con `CliqueFree 3` tienen `chromaticCardinal ≤ θ`;
  - `not_witness_diag` y `small_nonwitness` (corolario 2): $\theta^+$ no es testigo para $\theta^+$, y ningún $\lambda<\kappa$ lo es;
  - `limit_nonwitness` (proposición 3), con el grafo unión disjunta construido explícitamente;
  - `least_witness`: si $\lambda$ es testigo para $\theta^+$ y ningún cardinal menor lo es, entonces $\theta^{++}\le\lambda$ y $\lambda$ no es límite.

  `#print axioms` da en los cuatro casos solo `propext`, `Classical.choice` y `Quot.sound`. No hay `sorry` ni avisos. La salida está en `datos/lean_salida.txt`, con fecha y SHA-256. El esqueleto del teorema 1 sigue al de open-math-agents para $\aleph_1$. Cambié los valores por `θ.out` (de cardinal $\theta$), los niveles por `(Order.succ θ).ord.ToType` y los colores por `Option θ.out`. Lo demás (uniones disjuntas, componentes de un subgrafo, monotonía de `chromaticCardinal`) lo escribí aquí.
- **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió el texto ni el fichero). Rehíce a mano las pruebas del teorema 1 (las dos partes), del corolario 2 y de la proposición 3, y comparé los enunciados de Lean con `FormalConjectures/ErdosProblems/1175.lean`. Volví a compilar `Erdos1175Succ.lean` (mismo SHA-256) con la misma versión de Lean y de Mathlib: código de salida 0, sin avisos, y las mismas cuatro líneas de `#print axioms`. Control negativo: si en `diag_succ` se cambia $\le\theta$ por $<\theta$, el fichero ya no compila. La salida está en `datos/salida_comprobacion_independiente.txt`. Busqué de nuevo trabajos previos a las 02:25 CET del 27-12-2026 (página del problema, repositorios y código de GitHub con «1175», la wiki de plasma-ai y la fuente de Land, que cita a Bowler y Pitz); no encontré el caso de sucesores mayores que $\aleph_1$.
- **No formalizado:** el complemento, que usa Erdős–Rado, y la observación 4.
- **Revisión hostil, punto por punto:** (i) los vértices de la recursión tienen longitud $i<\theta^+$, así que están en $T_\theta$ sin condición de rango coinfinito; Land la usa, pero aquí no hace falta, como en Chen; (ii) $|\theta\cup\{*\}|=\theta$ solo porque $\theta$ es infinito; (iii) en 1.2, $H$ puede haber perdido vértices y aristas, pero solo se usan aristas de $H$ y la inyectividad de $t$; (iv) el triángulo final tiene sus tres aristas en $H$, no solo en $G_\theta$; (v) en la proposición 3, las componentes con $\mu<\kappa$ no hacen falta, porque $N\subseteq[\kappa,\lambda)$.

## 6. Qué queda abierto

- Lo principal: si $W(\kappa)\ne\emptyset$ en ZFC. Por el corolario 2, para $\kappa=\aleph_1$ el primer candidato es $\lambda=\aleph_2$. Según DotCSV, ese par es independiente de ZFC: es positivo en su modelo con CH y negativo en un modelo de Komjáth (Israel J. Math. 61, 1988). Lo de Komjáth lo cita DotCSV; no lo comprobé.
- (c) Una pregunta concreta que dejo planteada. Con $\neg$CH, ¿los subgrafos sin triángulos del grafo de Sierpiński son todos de número cromático numerable? Ese grafo une los pares de reales en que el orden usual coincide con un buen orden de tipo $2^{\aleph_0}$. Sus cadenas y anticadenas son numerables, y sus restricciones dan $\chi=\mu$ para cada $\aleph_1\le\mu\le2^{\aleph_0}$. Si la respuesta fuera sí, tendríamos $\min W(\aleph_1)>2^{\aleph_0}$ en ZFC, que coincide con el umbral $(2^{<\kappa})^+$ de DotCSV. El argumento de Land no se traslada. Necesita, para cada $t$, una etiqueta inyectiva en $\mathbb N$ de los elementos por debajo de $t$, coherente a lo largo de las cadenas. En ese orden los conjuntos superiores son dirigidos, así que la coherencia obliga a que la etiqueta de $x$ no dependa de $t$. Entonces tendría que ser inyectiva en un conjunto no numerable, lo que es imposible. No sé la respuesta.
- Para $\kappa$ límite no digo nada. Ni siquiera sé si $\lambda=\kappa$ falla en ZFC.

## 7. Reproducir

```
cd <proyecto formal-conjectures con Mathlib compilado, Lean v4.36.0>
lake env lean ruta/a/codigo/Erdos1175Succ.lean
```

La salida debe ser exactamente las cuatro líneas de `#print axioms` que figuran en `datos/lean_salida.txt`, con código de salida 0 y sin avisos. En esta máquina tarda unos 5 s.

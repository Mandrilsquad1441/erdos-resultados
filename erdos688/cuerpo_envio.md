# Erdős #688: $L(n)$ exacto para $230\le n\le 300$; el primer $n$ con $L(n)\ge 5$ es $n=239$

**Tipo:** resultado parcial y computacional (valores exactos con certificados comprobables). **No** dice nada sobre si $\epsilon_n=o(1)$. Cierra el hueco $230\le n\le 250$ que dejó abierto el envío de David Balsa (5g2wo9) y sigue hasta $n=300$.

## 1. Enunciado y notación

$\epsilon_n$ es el mayor exponente tal que hay una clase $a_p \pmod p$ para cada primo $n^{\epsilon_n}<p\le n$ que, juntas, cubren todo entero de $[1,n]$. Para un primo $q\le n$ escribo $P(n,q)=\{p \text{ primo}: q\le p\le n\}$ y digo que $P(n,q)$ **cubre** si alguna elección de una clase por primo cubre $[1,n]$. Sea $L(n)$ el mayor primo $q\le n$ tal que $P(n,q)$ cubre. Como en el informe del sitio (ec. 2.2), $\epsilon_n=\log L(n)/\log n$, leído como supremo.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/688, 27-07-2026): la reducción a $L(n)$, $\limsup\epsilon_n\le e^{-1}$ y la tabla exacta para $11\le n\le 70$.
- **backlands420** (e2ytdw, VERIFIED): $L(n)=3$ para $71\le n\le162$. **Fernando Moreno Ruiz** (vjsrpz, VERIFIED): $L(n)$ exacto para $11\le n\le179$. ZeroxLeVrai (GitHub, Lean): coberturas para $n\le100$. acikgozibrahim032-hub/erdos688-lean4-proof formaliza en Lean la cota inferior de Erdős y $\limsup\epsilon_n\le e^{-1}$, con valores exactos solo para $n\le30$.
- **David Balsa** (5g2wo9, VERIFIED, 24-12-2026; repositorio `davidbp87-droid/erdos-688-exact-L-to-229`, commit 231ccba): $L(n)=3$ para $180\le n\le229$ y $L(251)=5$, con árboles de certificados LP. Además publica coberturas con primos $\ge5$ en $n=251,252,253,257,258,260,261,262,263,267,269,270,271,272$ (luego $L(n)\ge5$ ahí, sin valor exacto salvo en 251) y coberturas con primos $\ge3$ para $180\le n\le272$. Según su README, $230\le n\le250$ quedó sin decidir: sus búsquedas en $n=230,231,232$ agotaron el tiempo y su búsqueda local en $241$–$250$ dejaba 1 o 2 puntos sin cubrir. La revisión del sitio concluye que el primer $n$ con $L(n)\ge5$ está entre 230 y 251.
- Busqué además en MathMining (solo esos tres envíos sobre #688), en la wiki de plasma-ai/erdos (E0688: abierto, sin reclamaciones), en GitHub (repositorios «erdos 688» y los de los autores anteriores, revisados de nuevo al terminar), en los issues de teorth/erdosproblems (nada sobre #688), en OEIS (la sucesión $L(n)$ no está) y en arXiv (solo trabajos sobre la función de Jacobsthal de primoriales completos). **No encontré** ningún valor de $L(n)$ para $230\le n\le250$, ningún valor exacto para $252\le n\le300$, ni ninguna prueba de que los primos $\ge7$ no cubren salvo en $n=251$.

## 3. Resultados

### Teorema 1 (d): valores exactos

| $n$ | $L(n)$ | cobertura con primos $\ge L(n)$ | los primos $\ge$ siguiente primo no cubren |
|---|---|---|---|
| 230–232 | 3 | $q=3$, una por $n$ | certificado $n=229$, $q=5$ y lema 2 |
| 233–238 | 3 | $q=3$, una por $n$ | certificado $n=233$, $q=5$ y lema 2 |
| 239–240 | **5** | $n=240$, primos $5..239$ | certificado $n=239$, $q=7$ |
| 241–250 | **5** | $n=250$, primos $5..241$ | certificado $n=241$, $q=7$ |
| 251–300 | 5 | una por bloque (ver abajo) | un certificado $q=7$ por bloque |

En el último tramo los bloques empiezan en los primos $251,257,263,269,271,277,281,283,293$. Las coberturas con primos $\ge5$ están en $n=256,262,268,270,276,280,282,292,300$ (el final de cada bloque) y los certificados $q=7$ en el primo inicial de cada bloque. Así, $\epsilon_n=\log3/\log n$ para $230\le n\le238$ y $\epsilon_n=\log5/\log n$ para $239\le n\le300$.

Lo nuevo es todo salvo $L(251)=5$ (Balsa) y las cotas $L(n)\ge3$ (y $L(n)\ge5$ en los catorce $n$ citados), que ya eran públicas. Mis coberturas son propias, no copiadas.

### Corolario 2 (d, con resultados citados)

Junto con $L(n)\le3$ para todo $n\le229$ (informe, Moreno, Balsa): **el menor $n$ con $L(n)\ge5$ es $n=239$.** Además $L(n)=5$ para todo $239\le n\le300$; no aparece ningún $n\le300$ con $L(n)\ge7$.

La cobertura de $[1,240]$ con los primos $5\le p\le239$ (clase $a$ módulo $p$, escrito $p{:}a$) es:
5:0 7:0 11:8 13:10 17:4 19:7 23:2 29:24 31:16 37:29 41:17 43:27 47:22 53:28 59:34 61:0 67:12 71:16 73:3 79:18 83:59 89:43 97:51 101:92 103:1 107:37 109:32 113:54 127:11 131:6 137:86 139:73 149:39 151:68 157:44 163:9 167:67 173:31 179:57 181:13 191:46 193:33 197:108 199:124 211:128 223:131 227:136 229:139 233:143 239:164.

## 4. Lemas y pruebas (a)

**Lema 1 (monotonía en $q$; lema 1 del artículo de Moreno).** Si $P(n,q)$ cubre y $q'<q$ es primo, $P(n,q')$ cubre. *Prueba:* las clases añadidas no descubren nada. Por eso $L(n)=q$ equivale a: $P(n,q)$ cubre y $P(n,q^+)$ no, con $q^+$ el primo siguiente a $q$. $\square$

**Lema 2 (monotonía en $n$ dentro de un hueco entre primos).** Sean $p_k<p_{k+1}$ primos consecutivos y $p_k\le n<n'<p_{k+1}$. Si $P(n,q)$ no cubre $[1,n]$, entonces $P(n',q)$ no cubre $[1,n']$; equivalentemente, una cobertura de $[1,n']$ por $P(n',q)$ es también una cobertura de $[1,n]$ por $P(n,q)$. *Prueba:* no hay primos en $(n,n']$, así que $P(n,q)=P(n',q)$, y $[1,n]\subset[1,n']$. $\square$

En consecuencia, dentro de cada bloque $[p_k,p_{k+1}-1]$ los $n$ con $L(n)\ge q$ forman un segmento inicial, y basta una cobertura al final del segmento y un certificado en el $n$ siguiente. Por ejemplo, $L(229)\le3$ da $L(230),L(231),L(232)\le3$ sin más cálculo; los tres casos que agotaron el tiempo de Balsa salen así.

**Lema 3 (validez de los certificados).** Sean $U\subseteq[1,n]$ los puntos aún no cubiertos y $R$ los primos aún libres.
(i) *Hoja.* Si unos pesos enteros $W_x\ge0$ ($x\in U$) cumplen $\sum_{p\in R}\max_a\sum_{x\in U,\,x\equiv a\,(p)}W_x<\sum_{x\in U}W_x$, ninguna elección de clases para $R$ cubre $U$. (Si las clases $a_p$ cubrieran $U$, cada $x$ aportaría $W_x$ al menos una vez al término de un primo cuya clase lo contiene, y el lado izquierdo sería $\ge\sum W_x$.) Es la condición $(*)$ de Balsa; con $W\equiv1$ es la cota de unión.
(ii) *Rama.* Se ramifica en el menor primo libre $p$. Basta un hijo por cada residuo $a$, salvo para los $a$ cuya clase no toca $U$: si una cobertura usa uno de esos $a$, los demás primos ya cubren $U$, y entonces cualquier hijo $a'$ existente también tendría cobertura.
(iii) *Simetría en la raíz.* $x\mapsto n+1-x$ permuta $[1,n]$ y lleva la clase $a$ a $n+1-a \pmod p$. Así que en la raíz (con $U=[1,n]$) basta un representante de cada par $\{a,\,n+1-a \bmod p\}$. $\square$

## 5. Método y comprobaciones

Programas (todos en `codigo/`):
- **bb688.c** (C): ramificación y poda exacta. Ramifica en los primos en orden creciente y usa la simetría (iii) en la raíz. Las hojas siguen el lema 3(i). Los pesos salen de un símplex revisado, escrito desde cero (sin resolutores externos), sobre el LP de cobertura fraccionaria; la coma flotante solo sirve para *encontrar* pesos. Cada hoja se comprueba en aritmética entera exacta antes de escribirse. Si la búsqueda vacía $U$, imprime la cobertura.
- **verify688.py** (Python, solo biblioteca estándar; código abajo): verificador independiente. Recalcula los primos por división, recorre cada árbol desde la definición con conjuntos y enteros exactos, comprueba cada desigualdad de hoja y que cada rama cubra todos los residuos según (ii)–(iii), y comprueba cada cobertura punto a punto. No comparte código con bb688.c, solo el formato del fichero.
- **table688.py**: verifica todo de nuevo y deduce $L(n)$ de forma mecánica con los lemas 1 y 2.
- **ls688.c**: búsqueda local (al estilo WalkSAT) de coberturas. Dio las coberturas con $q=3$, y con $q=5$ encontró por sí sola coberturas para $n=241$–$248$, pero no para $239,240,249,250$; esas las encontró bb688.
- **test_brute.py** y **negcontrols.py**: fuerza bruta y controles negativos.

Comprobaciones:
1. bb688 reproduce valores del informe del sitio. Con $q=3$ encuentra cobertura en $n=43,44,47,49,61,65,67,70$ y certifica que no la hay en $n=45,46,50,66$ (donde $L(n)=2$). Con $q=5$ certifica que no la hay en $n=60,66,67,100$.
2. Reproduce resultados de Balsa con otra implementación del LP. En $n=199$ da $L(199)\le3$ con 1639 nodos, el mismo número que su registro. En $n=229$ da $L(229)\le3$ con 5625 nodos (él tiene 5635). En $n=251$, el certificado $q=7$ es una sola hoja, como el suyo, y la cobertura de $n=256$ con primos $5..251$ da $L(251)\ge5$.
3. Fuerza bruta (todas las combinaciones de residuos) en 202 casos pequeños ($6\le n\le20$, $q\in\{2,3,5\}$, a lo sumo 7 primos): hay 18 con cobertura y 184 sin ella; coinciden todos con bb688, y todos sus certificados negativos pasan verify688.py.
4. verify688.py acepta los 13 certificados de `datos/certs`. En $n=229$ hay 316 ramas y 5309 hojas; en $n=233$ (primos $5..233$) hay 669 ramas y 14 852 hojas, con profundidad 14; en $q=7$ hay una hoja en la raíz, o una rama y 4 hojas en $n=281,283,293$. También acepta las 63 coberturas de `datos/coberturas.txt`: $q=3$ para $229\le n\le280$ y $q=5$ al final de cada bloque.
5. Controles negativos sobre el certificado de $n=229$: multiplicar un peso de una hoja por 1000 (tres veces), borrar un subárbol hijo de la raíz y declarar la simetría en una rama que no es la raíz. verify688.py rechaza los cinco.
6. table688.py, partiendo solo de los ficheros verificados, devuelve `n = 229..238 : L(n) = 3 (exact)` y `n = 239..300 : L(n) = 5 (exact)`.

Tiempos, con 1 hilo y `nice`: $n=229$ tarda 108 s y $n=233$ tarda 211 s. Cada certificado $q=7$ tarda menos de 2 s. Cada cobertura tarda entre menos de 1 s y 7 min (la de $n=300$). La verificación completa en Python tarda menos de 1 min.

Coherencia: la cobertura de $[1,239]$ con primos $\ge5$ no contradice el certificado de $n=233$, porque usa el primo 239, que en $n=233$ no está. En general, un certificado hecho en $n_0$ con primos hasta $P_0$ solo se aplica a los $n\ge n_0$ cuyo mayor primo $\le n$ es $P_0$, y table688.py lo comprueba.

## 6. Qué queda abierto

Si $\epsilon_n=o(1)$, que es la pregunta de Erdős; esto es solo una tabla finita. Tampoco sé el primer $n$ con $L(n)\ge7$: no hay ninguno con $n\le300$, y los certificados $q=7$ empiezan a necesitar ramas en $n=281$.

## 7. Reproducir

```
cd codigo && cc -O3 -march=native -o bb688 bb688.c -lm && cc -O3 -o ls688 ls688.c && mkdir -p certs
./bb688 233 5 233 certs/n233_q5_P233.txt      # RESULT ... cover=NO (unos 3,5 min)
./bb688 240 5 239 certs/x.txt                 # RESULT ... cover=YES e imprime la cobertura
python3 verify688.py ../datos/certs/n233_q5_P233.txt.gz
python3 table688.py 229 300 ../datos/coberturas.txt ../datos/certs/*.gz
python3 test_brute.py ; python3 negcontrols.py ../datos/certs/n229_q5_P229.txt.gz ../datos/coberturas.txt
```
Los bloques de $251$ a $300$ los recorrió `drive.py 251 300 900 log.jsonl`, que llama a bb688 al final de cada bloque con $q=5$ y al principio con $q=7$.

### verify688.py
```python
#!/usr/bin/env python3
"""Independent verifier for Erdos #688 certificates (stdlib only, exact integers).

Certificate format (one token group per line, tree in preorder):
  N n q P                      header: points 1..n, primes q <= p <= P
  [PREFIX p:a,p:a,...]         optional: residues of the first primes are fixed
  U                            leaf: plain union bound (all weights 1)
  L k x1 w1 ... xk wk          leaf: integer weights w_x > 0 on points x of the current U
  B p r                        branch on the next prime p (r=1: root mirror reduction used)
  C a                          child: prime p takes residue a; followed by its subtree
  E                            end of the children of the current branch node
A leaf with uncovered set U and remaining primes R is valid iff
  sum_{p in R} max_a sum_{x in U, x = a mod p} w_x  <  sum_{x in U} w_x .
A branch node on p is valid iff every residue a mod p is accounted for:
  (i) it has a child, or (ii) U contains no point = a (mod p) and some child exists,
  or (iii) r=1, the node is the root of a full problem (U=[1,n], no prefix) and the
  mirror residue (n+1-a) mod p has a child.
Usage: verify688.py cert.txt[.gz]   -> prints NOCOVER-VERIFIED n q P (or raises)
       verify688.py --cover n q P "p:a p:a ..."   -> checks an explicit covering
       verify688.py --covers file                 -> checks every line "n q P p:a ..." of a file
"""
import sys, gzip


def opentext(path):
    return gzip.open(path, 'rt') if path.endswith('.gz') else open(path)


def primes_between(lo, hi):
    out = []
    for m in range(max(2, lo), hi + 1):
        if all(m % d for d in range(2, int(m ** 0.5) + 1)):
            out.append(m)
    return out


class Bad(Exception):
    pass


def check_leaf(U, R, wts):
    tot = sum(wts.values())
    if tot <= 0:
        raise Bad("nonpositive total weight")
    s = 0
    for p in R:
        sums = [0] * p
        for x, w in wts.items():
            sums[x % p] += w
        s += max(sums)
        if s >= tot:
            raise Bad("leaf inequality fails")
    return True


def verify_cert(path):
    lines = [ln.split() for ln in opentext(path) if ln.strip()]
    pos = 0
    hdr = lines[pos]; pos += 1
    if hdr[0] != 'N':
        raise Bad("no header")
    n, q, P = map(int, hdr[1:4])
    primes = primes_between(q, P)
    U = set(range(1, n + 1))
    k = 0
    prefix = None
    if lines[pos][0] == 'PREFIX':
        prefix = lines[pos][1]
        pos += 1
        for tok in prefix.split(','):
            p, a = map(int, tok.split(':'))
            if p != primes[k]:
                raise Bad("prefix out of order")
            U = {x for x in U if x % p != a}
            k += 1
    stats = {'U': 0, 'L': 0, 'B': 0}

    def node(U, k, is_root):
        nonlocal pos
        t = lines[pos]; pos += 1
        R = primes[k:]
        if t[0] == 'U':
            check_leaf(U, R, {x: 1 for x in U})
            stats['U'] += 1
            return
        if t[0] == 'L':
            cnt = int(t[1])
            if len(t) != 2 + 2 * cnt:
                raise Bad("bad leaf length")
            wts = {}
            for i in range(cnt):
                x, w = int(t[2 + 2 * i]), int(t[3 + 2 * i])
                if x not in U or w <= 0 or x in wts:
                    raise Bad("weight on a point outside U / nonpositive / repeated")
                wts[x] = w
            check_leaf(U, R, wts)
            stats['L'] += 1
            return
        if t[0] == 'B':
            p, r = int(t[1]), int(t[2])
            if k >= len(primes) or p != primes[k]:
                raise Bad("branch prime is not the next prime")
            if r == 1 and not (is_root and len(U) == n and prefix is None):
                raise Bad("mirror reduction used away from the full root")
            done = set()
            while True:
                c = lines[pos]
                if c[0] == 'E':
                    pos += 1
                    break
                if c[0] != 'C':
                    raise Bad("expected child")
                pos += 1
                a = int(c[1])
                if not (0 <= a < p) or a in done:
                    raise Bad("bad/repeated residue")
                done.add(a)
                node({x for x in U if x % p != a}, k + 1, False)
            if not done:
                raise Bad("branch without children")
            for a in range(p):
                if a in done:
                    continue
                if not any(x % p == a for x in U):
                    continue  # (ii) empty class: dominated by any existing child
                if r == 1 and ((n + 1 - a) % p) in done:
                    continue  # (iii) mirror image of a checked residue
                raise Bad("residue %d mod %d not accounted for" % (a, p))
            stats['B'] += 1
            return
        raise Bad("unknown line " + " ".join(t[:3]))

    node(U, k, True)
    if pos != len(lines):
        raise Bad("trailing lines")
    return n, q, P, prefix, stats


def verify_cover(n, q, P, assign):
    primes = primes_between(q, P)
    A = {}
    for tok in assign.split():
        p, a = map(int, tok.split(':'))
        A[p] = a % p
    if sorted(A) != primes:
        raise Bad("assignment primes differ from the primes q..P")
    for x in range(1, n + 1):
        if not any(x % p == a for p, a in A.items()):
            raise Bad("point %d uncovered" % x)
    return True


if __name__ == '__main__':
    if sys.argv[1] == '--covers':
        # file with lines "n q P p:a p:a ..." ; every line is checked
        cnt = 0
        for ln in opentext(sys.argv[2]):
            t = ln.split()
            if not t or t[0].startswith('#'):
                continue
            n, q, P = map(int, t[:3])
            if P > n:
                raise Bad("P > n")
            verify_cover(n, q, P, ' '.join(t[3:]))
            cnt += 1
        print("COVERS-VERIFIED %d lines" % cnt)
    elif sys.argv[1] == '--cover':
        n, q, P = map(int, sys.argv[2:5])
        verify_cover(n, q, P, sys.argv[5])
        print("COVER-VERIFIED n=%d q=%d P=%d" % (n, q, P))
    else:
        n, q, P, prefix, st = verify_cert(sys.argv[1])
        print("NOCOVER-VERIFIED n=%d q=%d P=%d prefix=%s branch=%d lp_leaves=%d union_leaves=%d"
              % (n, q, P, prefix, st['B'], st['L'], st['U']))
```

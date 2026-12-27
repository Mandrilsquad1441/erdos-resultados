# Erdős #32: 16 desplazamientos cubren $[2,1265]$, así que $M(16)\ge1265$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos32 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Es una cota inferior nueva para una cantidad finita ligada al problema, dada por un conjunto explícito que cualquiera puede comprobar en segundos. **No** se da el valor exacto de $M(16)$ y **no** se avanza en la pregunta asintótica del problema.

## 1. La cantidad

Sigo la definición de Txena (envío verificado [xjtd39](https://erdosproblemaday.com/submission/xjtd39), 23 dic 2026). Un conjunto $A$ de enteros $\ge0$ («desplazamientos», el 0 incluido) **cubre** $[2,N]$ si todo entero $n$ con $2\le n\le N$ se escribe $n=p+a$ con $p$ primo y $a\in A$. $f(N)$ es el menor $|A|$ que cubre $[2,N]$, y $M(k)$ es el mayor $N$ que se puede cubrir con $k$ desplazamientos. Es la versión finita de la pregunta del problema: cuántos desplazamientos hacen falta para que los primos trasladados cubran todos los enteros hasta $N$.

## 2. Lo que ya estaba publicado (crédito)

- **Txena** ([xjtd39](https://erdosproblemaday.com/submission/xjtd39), verificado): $M(1),\dots,M(15)=3,8,14,26,39,94,118,149,179,302,395,534,591,802,958$, y un conjunto de 16 desplazamientos que cubre $[2,1210]$.
- **David Balsa** ([kl3z3h](https://erdosproblemaday.com/submission/kl3z3h), enviado el 27 dic 2026 a las 15:49 UTC, verificado): $\{0,1,2,3,4,5,58,72,74,76,77,78,109,131,217,219\}$ cubre $[2,1243]$ y falla en 1244, luego $M(16)\ge1243$. No afirma ningún valor exacto.
- **David Balsa** ([qohdoj](https://erdosproblemaday.com/submission/qohdoj), 27 dic 2026, 17:30 UTC): cotas inferiores para $M(17),\dots,M(20)$; la revisión del sitio encontró otras mayores. No trata $M(16)$.
- Los demás envíos del problema (j2r2lv, r5qbv2, zctrz9, z2au9p, pnvco3) estudian otras cantidades.

## 3. Resultado

$$A=\{0,1,2,3,4,6,25,31,45,47,50,123,166,218,239,388\},\qquad |A|=16.$$

**Proposición.** $A$ cubre $[2,1265]$. Por tanto $M(16)\ge1265$, y junto con $M(15)=958$ (Txena) se tiene $f(N)=16$ para $959\le N\le1265$.

*Comprobación.* Para cada $n\in[2,1265]$ el archivo `datos/testigos.txt` da un $a\in A$ con $n-a$ primo (1264 líneas, una por $n$). Basta una criba hasta 1265. El primer $n$ sin cubrir es 1266: los dieciséis números $1266-a$ son 1266, 1265, 1264, 1263, 1262, 1260, 1241, 1235, 1221, 1219, 1216, 1143, 1100, 1048, 1027 y 878, todos compuestos.

Ningún desplazamiento sobra: al quitar cualquiera de los 16, la cobertura falla antes de 1265 (el fallo más tardío aparece en 671 y corresponde a quitar el 388; lista completa en `datos/verificacion.txt`).

La parte $f(N)=16$ para $959\le N\le1265$ usa también $M(15)=958$, es decir, que 15 desplazamientos no cubren $[2,959]$; eso es de Txena y aquí no se vuelve a demostrar.

## 4. Cómo se encontró

El programa de búsqueda exhaustiva `codigo/busqueda_rvj.c` (ramificación y poda: ramifica en el objetivo sin cubrir con menos desplazamientos posibles y poda con cotas de conteo por clases módulo 3) se lanzó para decidir si algún conjunto de 16 desplazamientos cubre $[2,1246]$. Tras 672 s con 4 hilos devolvió el conjunto $A$ de arriba (salida en `datos/rvj_N1246_K16.txt`), que resultó cubrir hasta 1265. Antes, el mismo programa reprodujo la tabla de Txena para $k\le14$ (cobertura en $M(k)$ y ninguna en $M(k)+1$) y para $k=15$ confirmó que no hay cobertura de $[2,959]$. Otro programa del equipo había encontrado antes, por búsqueda local, el conjunto $\{0,2,3,4,5,7,8,12,79,111,116,133,219,221,258,280\}$, que cubre $[2,1245]$.

El hallazgo depende solo de la comprobación del §3, no de que el programa de búsqueda sea correcto.

## 5. Qué no se afirma

No afirmo que $M(16)=1265$. Hay en marcha una búsqueda exhaustiva para saber si 16 desplazamientos pueden cubrir $[2,1266]$; no ha terminado y no digo nada sobre ella.

## 6. Comprobación independiente

Tres comprobadores escritos por separado dan el mismo resultado: cubre $[2,1265]$ y el primer fallo es 1266.

- `codigo/verificar_cobertura.py`: el del coordinador, que además escribe `datos/testigos.txt` y la prueba de que ningún desplazamiento sobra.
- `codigo/check_cover_revisor.py` y `codigo/check_cover_solver.py`: los de los dos agentes del equipo.

Como control, los dos comprobadores de los agentes reproducen el 1243 de Balsa (primer fallo en 1244).

## 7. Reproducir

```
cd datos
python3 ../codigo/verificar_cobertura.py 1265
python3 ../codigo/check_cover_revisor.py 1265 0 1 2 3 4 6 25 31 45 47 50 123 166 218 239 388
cc -O3 -pthread -o rvj ../codigo/busqueda_rvj.c   # opcional: la búsqueda que encontró A
```

**Lo nuevo es** solo esto: el conjunto explícito $A$ de 16 desplazamientos que cubre $[2,1265]$, que da $M(16)\ge1265$ y mejora la cota $M(16)\ge1243$ que David Balsa publicó hoy (kl3z3h). La definición y la tabla $M(1..15)$ son de Txena; la cota 1243 es de Balsa. No se da ningún valor exacto ni cota superior de $M(16)$. Busqué antes de enviar: la página del problema (8 envíos), cada envío de #32 y GitHub, el 27 dic 2026 a las 20:58 CET; ninguno da $M(16)\ge1244$.

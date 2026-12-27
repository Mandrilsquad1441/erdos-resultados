# Erdős #32: 16 desplazamientos cubren $[2,1270]$, así que $M(16)\ge1270$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos32 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Es una cota inferior nueva para una cantidad finita ligada al problema, dada por un conjunto explícito que cualquiera puede comprobar en segundos. **No** se da el valor exacto de $M(16)$ y **no** se avanza en la pregunta asintótica del problema.

**Nota:** este texto sustituye al que envié por correo el 27 dic 2026 a las 21:01 CET sobre este mismo problema, que daba $M(16)\ge1265$. Es el mismo trabajo: las dos búsquedas exhaustivas del equipo terminaron después y encontraron un conjunto mejor.

## 1. La cantidad

Sigo la definición de Txena (envío verificado [xjtd39](https://erdosproblemaday.com/submission/xjtd39), 23 dic 2026). Un conjunto $A$ de enteros $\ge0$ («desplazamientos», el 0 incluido) **cubre** $[2,N]$ si todo entero $n$ con $2\le n\le N$ se escribe $n=p+a$ con $p$ primo y $a\in A$. $f(N)$ es el menor $|A|$ que cubre $[2,N]$, y $M(k)$ es el mayor $N$ que se puede cubrir con $k$ desplazamientos. Es la versión finita de la pregunta del problema: cuántos desplazamientos hacen falta para que los primos trasladados cubran todos los enteros hasta $N$.

## 2. Lo que ya estaba publicado (crédito)

- **Txena** ([xjtd39](https://erdosproblemaday.com/submission/xjtd39), verificado): $M(1),\dots,M(15)=3,8,14,26,39,94,118,149,179,302,395,534,591,802,958$, y un conjunto de 16 desplazamientos que cubre $[2,1210]$.
- **David Balsa** ([kl3z3h](https://erdosproblemaday.com/submission/kl3z3h), enviado el 27 dic 2026 a las 15:49 UTC, verificado): $\{0,1,2,3,4,5,58,72,74,76,77,78,109,131,217,219\}$ cubre $[2,1243]$ y falla en 1244, luego $M(16)\ge1243$. No afirma ningún valor exacto.
- **David Balsa** ([qohdoj](https://erdosproblemaday.com/submission/qohdoj), 27 dic 2026, 17:30 UTC): cotas inferiores para $M(17),\dots,M(20)$; la revisión del sitio encontró otras mayores. No trata $M(16)$.
- Los demás envíos del problema (j2r2lv, r5qbv2, zctrz9, z2au9p, pnvco3) estudian otras cantidades.

## 3. Resultado

$$A=\{0,1,4,5,6,7,16,17,20,21,24,25,44,45,278,279\},\qquad |A|=16.$$

Tiene una forma sencilla: $A=B\cup(B+1)$ con $B=\{0,4,6,16,20,24,44,278\}$, es decir, ocho parejas de desplazamientos consecutivos.

**Proposición.** $A$ cubre $[2,1270]$. Por tanto $M(16)\ge1270$, y junto con $M(15)=958$ (Txena) se tiene $f(N)=16$ para $959\le N\le1270$.

*Comprobación.* Para cada $n\in[2,1270]$ el archivo `datos/testigos.txt` da un $a\in A$ con $n-a$ primo (1269 líneas, una por $n$, con el primo al lado). Basta una criba hasta 1270. El primer $n$ sin cubrir es 1271: los dieciséis números $1271-a$ son 1271, 1270, 1267, 1266, 1265, 1264, 1255, 1254, 1251, 1250, 1247, 1246, 1227, 1226, 993 y 992, todos compuestos (los impares: $1271=31\cdot41$, $1267=7\cdot181$, $1265=5\cdot11\cdot23$, $1255=5\cdot251$, $1251=9\cdot139$, $1247=29\cdot43$, $1227=3\cdot409$, $993=3\cdot331$; los otros ocho son pares).

Ningún desplazamiento sobra: al quitar cualquiera de los 16, la cobertura falla antes de 1270 (el fallo más tardío aparece en 344 y corresponde a quitar el 7; lista completa en `datos/verificacion.txt`).

La parte $f(N)=16$ para $959\le N\le1270$ usa también $M(15)=958$, es decir, que 15 desplazamientos no cubren $[2,959]$; eso es de Txena y aquí no se vuelve a demostrar (una de nuestras búsquedas lo reprodujo, ver §4).

## 4. Cómo se encontró

Dos agentes del equipo escribieron por separado dos programas de búsqueda exhaustiva con métodos distintos y los lanzaron para decidir si algún conjunto de 16 desplazamientos cubre $[2,1266]$. **Los dos encontraron este mismo conjunto $A$.**

- `codigo/busqueda_rvj.c` (ramificación y poda sobre desplazamientos pares e impares a la vez; ramifica en el objetivo sin cubrir con menos desplazamientos posibles y poda con cotas de conteo por clases módulo 3). Con 4 hilos devolvió $A$ tras 6185 s (salida en `datos/rvj_N1266_K16.txt`).
- `codigo/busqueda_paridad/` (`half.c`, `bb2.c`, `run_case2.sh`): separa por paridad. Un 16-recubrimiento tiene como mucho 8 desplazamientos pares o como mucho 7 impares; el programa enumera una de las dos mitades dejando «huecos» y completa cada hoja con una búsqueda exhaustiva. Con 6 hilos recorrió las 504 588 hojas de la primera mitad (8915 s) y en la etapa de completado encontró coberturas; la primera es $A$ (resumen en `datos/paridad_N1266_K16.txt`).

Calibración: el primer programa reprodujo la tabla de Txena para $k\le14$ (cobertura en $M(k)$ y ninguna en $M(k)+1$) y confirmó que 15 desplazamientos no cubren $[2,959]$; el segundo reprodujo los pares $M(k)$ / $M(k)+1$ para $10\le k\le15$.

Antes, el primer programa, lanzado para $[2,1246]$, había encontrado $\{0,1,2,3,4,6,25,31,45,47,50,123,166,218,239,388\}$, que cubre $[2,1265]$ (salida en `datos/rvj_N1246_K16.txt`; es el conjunto del correo anterior), y una búsqueda local del otro agente había encontrado $\{0,2,3,4,5,7,8,12,79,111,116,133,219,221,258,280\}$, que cubre $[2,1245]$.

El hallazgo depende solo de la comprobación del §3, no de que los programas de búsqueda sean correctos.

## 5. Qué no se afirma

No afirmo que $M(16)=1270$. Nadie del equipo ha decidido si 16 desplazamientos pueden cubrir $[2,1271]$: esa búsqueda no se ha hecho. Tampoco hay ninguna cota superior de $M(16)$ en este envío.

## 6. Comprobación independiente

Tres comprobadores escritos por separado dan el mismo resultado: cubre $[2,1270]$ y el primer fallo es 1271.

- `codigo/verificar_cobertura.py`: el del coordinador, que además escribe `datos/testigos.txt` y la prueba de que ningún desplazamiento sobra.
- `codigo/check_cover_revisor.py` y `codigo/check_cover_solver.py`: los de los dos agentes del equipo (división por tentativa, sin criba ni bibliotecas).

Como control, los dos comprobadores de los agentes reproducen el 1243 de Balsa (primer fallo en 1244).

## 7. Reproducir

```
cd datos
python3 ../codigo/verificar_cobertura.py 1270
python3 ../codigo/check_cover_revisor.py 1270 0 1 4 5 6 7 16 17 20 21 24 25 44 45 278 279
python3 ../codigo/check_cover_solver.py 1270 0 1 4 5 6 7 16 17 20 21 24 25 44 45 278 279
cc -O3 -pthread -o rvj ../codigo/busqueda_rvj.c   # opcional: una de las búsquedas que encontró A
```

**Lo nuevo es** solo esto: el conjunto explícito $A$ de 16 desplazamientos que cubre $[2,1270]$, que da $M(16)\ge1270$ y mejora la cota $M(16)\ge1243$ que David Balsa publicó hoy (kl3z3h). La definición y la tabla $M(1..15)$ son de Txena; la cota 1243 es de Balsa. No se da ningún valor exacto ni cota superior de $M(16)$. Busqué antes de enviar: la página del problema (8 envíos, ninguno nuevo desde las 20:58), cada envío de #32 y GitHub, el 27 dic 2026 a las 22:56 CET; ninguno da $M(16)\ge1244$.

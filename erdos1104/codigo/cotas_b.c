/* Metodo B (C, escrito aparte de cotas_a.py): cota superior U(n) >= f(n) por recursion en n.
   f(n) = maximo de chi sobre grafos sin triangulos de n vertices; f es no decreciente.
   Si G (n vertices) tiene chi = k, tiene un subgrafo inducido k-critico por vertices G' con m <= n vertices, y:
     k-1 <= chi(G'-I) <= f(m - a(m))           (I independiente maximo, alpha(G') >= a(m))
     k-1 <= chi(G'-N[v]) <= f(m - 1 - D(k))   (v de grado maximo, Delta(G') >= D(k): Brooks / Kostochka)
   Por tanto f(n) <= max_{m<=n} g(m), g(m) = max{k : U(m-a(m)) >= k-1 y U(m-1-D(k)) >= k-1}.
   Base: U(n) = valor conocido para n <= nbase.  a(m) = max{t : Rsup(3,t) <= m}.
   uso: cotas_b nbase f_en_base kmin_kostochka fuente(0=DS1.18, 1=solo revisadas, 2=GR2013 sin Angeltveit) nmax
        ej.: cotas_b 32 5 1 0 200    (f(n)<=5 para n<=32, es decir h_3(6)>=33)
             cotas_b 1 1 1 0 12      (solo U(1)=1: base minima, para comparar con fuerza bruta)
   kmin_kostochka = 0 desactiva Kostochka (solo Brooks). */
#include <stdio.h>
#include <stdlib.h>
static int Rsup[64];          /* Rsup[t] = cota superior de R(3,t) */
static int U[100000];
static int amin(int m){       /* alpha minima garantizada: mayor t con Rsup[t] <= m */
  int t = 1; while (t + 1 < 64 && Rsup[t + 1] <= m) t++; return t; }
static int Dk(int k, int kost){ /* cota inferior del grado maximo de un grafo k-critico sin triangulos */
  int d;
  if (k <= 1) return 0; if (k == 2) return 1; if (k == 3) return 2;   /* K2, ciclo impar */
  d = k;                                                               /* Brooks (k>=4) */
  if (kost) { int q = (3 * (k - 2) + 1) / 2; if (q > d) d = q; }       /* chi <= 2Delta/3 + 2 */
  return d; }
int main(int argc, char **argv){
  int nbase = atoi(argv[1]), fb = atoi(argv[2]), kost = atoi(argv[3]), src = atoi(argv[4]), nmax = atoi(argv[5]);
  int ex[10] = {0, 1, 3, 6, 9, 14, 18, 23, 28, 36};
  int ds1[24] = {0,0,0,0,0,0,0,0,0,0, 41, 50, 59, 68, 77, 87, 97, 109, 120, 132, 145, 157, 171, 185};
  int t, n, m, k;
  for (t = 1; t <= 9; t++) Rsup[t] = ex[t];
  for (t = 10; t < 64; t++) {                       /* recursion R(3,t) <= R(3,t-1) + t, y tabla */
    int r = Rsup[t - 1] + t;
    if (src == 0 && t <= 23 && ds1[t] < r) r = ds1[t];
    if (src == 2) { if (t == 10 && 42 < r) r = 42; if (t == 11 && 50 < r) r = 50; if (t == 13 && 68 < r) r = 68;
                    if (t == 14 && 77 < r) r = 77; if (t == 15 && 87 < r) r = 87; if (t == 16 && 98 < r) r = 98; }
    if (src == 1) { if (t == 10 && 41 < r) r = 41; if (t == 11 && 50 < r) r = 50; if (t == 13 && 68 < r) r = 68;
                    if (t == 14 && 77 < r) r = 77; if (t == 15 && 87 < r) r = 87; if (t == 16 && 98 < r) r = 98; }
    Rsup[t] = r; }
  /* base: U creciente con U(n) = 1,2,2,2,3.. no se usa salvo U(n)=fb para la n de la base; para n<nbase
     usamos los valores exactos conocidos de f: h_3 = 1,2,5,11,22 */
  { int h[6] = {0, 1, 2, 5, 11, 22};
    for (n = 0; n <= nbase; n++) { int v = 0; for (k = 1; k <= 5; k++) if (h[k] <= n) v = k; U[n] = v; }
    if (nbase >= 22 && U[nbase] != fb) { fprintf(stderr, "base inconsistente\n"); return 1; }
    U[nbase] = fb; }
  for (n = nbase + 1; n <= nmax; n++) {
    int best = U[n - 1];
    for (m = n; m <= n; m++) {                     /* max_{m<=n} g(m) = max(U(n-1), g(n)) */
      for (k = 1; k < 1000; k++) {                 /* las k factibles forman un segmento inicial */
        int r1 = m - amin(m), ok = (U[r1] >= k - 1);
        if (k >= 3) { int r2 = m - 1 - Dk(k, kost);   /* (D) solo vale para k >= 3 */
                      ok = ok && r2 >= 0 && U[r2] >= k - 1; }
        if (!ok) break;
        if (k > best) best = k; } }
    U[n] = best; }
  printf("base: f(n) exacto para n<=%d (f(%d)=%d); Kostochka=%d; fuente R(3,t)=%s\n", nbase, nbase, fb, kost, src == 2 ? "GR2013 (sin Angeltveit)" : src ? "revisadas" : "DS1.18");
  for (n = nbase + 1; n <= nmax; n++) if (U[n] != U[n - 1]) printf("U(n) sube a %d en n=%d  => h_3(%d) >= %d\n", U[n], n, U[n], n);
  return 0; }

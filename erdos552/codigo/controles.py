#!/usr/bin/env python3
# Controles de los verificadores de Python.  Uso: python3 codigo/controles.py   (desde la carpeta que contiene codigo/ y datos/)
import subprocess, sys, random, os, tempfile
C = os.path.dirname(os.path.abspath(__file__))
D = os.path.join(C, "..", "datos")
def run(script, args):
    r = subprocess.run([sys.executable, os.path.join(C, script)] + [str(a) for a in args], capture_output=True, text=True)
    return r.returncode, (r.stdout.strip().splitlines() or ["(sin salida)"])[-1]
def tmp(texto):
    with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as tf: tf.write(texto)
    return tf.name
print("== positivos: valores ya conocidos, con testigos generados por el mismo metodo")
rc, last = run("verifica_aristas.py", [os.path.join(D, "control_q9_aristas.txt"), 64, 73]); print("q=9 (Parsons, f(64)=73):", last); assert rc == 0
for q, f, esperado in ((11, "control_q11_t8.txt", "R(C4, K_{1,102}) = 113"), (17, "control_q17_t12.txt", "R(C4, K_{1,260}) = 277"), (13, "control_q13_t8.txt", "R(C4, K_{1,148}) = 161")):
    rc, last = run("verifica.py", [q, os.path.join(D, f)]); print("q=%d:" % q, last); assert rc == 0 and esperado in last
rng = random.Random(552)
print("== negativos, verificador geometrico: cambiar un punto borrado por otro al azar (20 intentos por caso)")
for q in (19, 23, 29):
    pts = [l.strip() for l in open(os.path.join(D, "q%d_borrados.txt" % q)) if l.strip()]
    todos = ["1 %d %d" % (a, b) for a in range(q) for b in range(q)] + ["0 1 %d" % b for b in range(q)] + ["0 0 1"]
    rech = 0
    for _ in range(20):
        i = rng.randrange(len(pts)); nuevo = rng.choice([p for p in todos if p not in pts])
        fn = tmp("\n".join(pts[:i] + [nuevo] + pts[i + 1:]) + "\n"); rc, last = run("verifica.py", [q, fn]); os.unlink(fn)
        rech += (rc != 0)
    print("q = %d: rechazados %d de 20" % (q, rech)); assert rech == 20
print("== negativos, verificador de aristas")
casos = (("q19", 330, 349), ("q23", 492, 515), ("q29", 794, 823), ("q25", 584, 609), ("q49", 2324, 2373))
for nombre, n, M in casos:
    E = [tuple(int(x) for x in l.split()) for l in open(os.path.join(D, nombre + "_aristas.txt")) if l.strip()]
    nb = {}
    for a, b in E: nb.setdefault(a, set()).add(b); nb.setdefault(b, set()).add(a)
    # (1) anadir una arista que cierra un camino de longitud 3 (crea un C4)
    a = rng.choice(sorted(nb)); b = rng.choice(sorted(nb[a])); c = rng.choice(sorted(x for x in nb[b] if x != a and x not in nb[a])); d = rng.choice(sorted(x for x in nb[c] if x not in (a, b) and x not in nb[a]))
    fn = tmp("".join("%d %d\n" % e for e in E) + "%d %d\n" % (a, d)); rc1, l1 = run("verifica_aristas.py", [fn, n, M]); os.unlink(fn)
    # (2) quitar una arista de un vertice de grado minimo (baja el grado minimo)
    dmin = min(len(s) for s in nb.values()); v = rng.choice(sorted(x for x in nb if len(nb[x]) == dmin)); u = rng.choice(sorted(nb[v]))
    fn = tmp("".join("%d %d\n" % e for e in E if set(e) != {u, v})); rc2, l2 = run("verifica_aristas.py", [fn, n, M]); os.unlink(fn)
    print("%s: arista anadida -> %s ; arista quitada -> %s" % (nombre, l1, l2)); assert rc1 != 0 and rc2 != 0
print("CONTROLES SUPERADOS")

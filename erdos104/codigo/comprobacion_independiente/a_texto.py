# Convierte un fichero de certificados JSON-lines al formato de entrada de cnt104.c:
# n rn rd declarados x1 y1 x2 y2 ...
import json,sys
for l in open(sys.argv[1]):
    r=json.loads(l); rn,rd=(r['R2']+'/1').split('/')[:2]
    print(f"{r['n']} {rn} {rd} {r['circles']} "+' '.join(p.replace(',',' ') for p in r['pts'].split()))

# For each a, query OEIS for the two largest solutions (n > 10^6) of F_a with omega<=7.
import re, json, time, subprocess, sys
sol = {}
for l in open('dfs_R7_a1_100.txt'):
    m = re.match(r'a=(\d+) R=7 sols=\[(.*)\]', l)
    if m: sol[int(m.group(1))] = sorted(int(x) for x in m.group(2).split(',') if x.strip())
out = open('oeis_screen.txt', 'w')
for a in range(1, 101):
    for n in [x for x in sol[a] if x > 10**6][-2:]:
        url = 'https://oeis.org/search?q=%d&fmt=json' % n
        try:
            d = json.loads(subprocess.run(['curl','-sS','-m','60',url],capture_output=True,text=True).stdout or 'null')
            res = d if isinstance(d, list) else ((d or {}).get('results') or [])
            hits = [('A%06d' % r['number'], r['name'][:70]) for r in (res or [])]
        except Exception as e:
            hits = ['ERR %s' % e]
        out.write('%d %d %s\n' % (a, n, hits)); out.flush()
        time.sleep(1.2)
out.close()

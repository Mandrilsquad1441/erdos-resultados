import re, sys
N = int(sys.argv[1])
c = {}
for l in open('census.log'):
    m = re.match(r'n=(\d+) .*structures\(up to translation\)=(\d+) canonical\(up to multipliers\)=(\d+) equivariant=(\d+) general=(\d+) fail=(\d+)', l)
    if m: c[int(m[1])] = tuple(map(int, m.groups()[1:]))
f = lambda x: f"{x:,}".replace(',', ' ')
rows = [n for n in range(4, N + 1)]
half = (len(rows) + 1) // 2
print('| $n$ | espacios | clases | equiv. | $n$ | espacios | clases | equiv. |')
print('|---|---|---|---|---|---|---|---|')
for i in range(half):
    a = rows[i]; b = rows[i + half] if i + half < len(rows) else None
    sa = f"| {a} | {f(c[a][0])} | {f(c[a][1])} | {f(c[a][2])} "
    sb = f"| {b} | {f(c[b][0])} | {f(c[b][1])} | {f(c[b][2])} |" if b else "| | | | |"
    print(sa + sb)
tot_cl = sum(c[n][1] for n in rows); tot_sp = sum(c[n][0] for n in rows)
print('TOTCLASES', f(tot_cl), 'TOTESPACIOS', f(tot_sp), 'EQUIV', f(sum(c[n][2] for n in rows)), 'GEN', f(sum(c[n][3] for n in rows)))

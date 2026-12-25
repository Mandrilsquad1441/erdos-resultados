# negctl.py - mutations of a valid prefix must be rejected by ./verify (run in the directory holding verify)
import sys, struct, subprocess, os
fn = sys.argv[1]
d = open(fn, 'rb').read(); a = list(struct.unpack('<%dQ' % (len(d) // 8), d))
def run(b, tag):
    out = 'neg_tmp.bin'   # written in the current directory, removed afterwards
    open(out, 'wb').write(struct.pack('<%dQ' % len(b), *b))
    r = subprocess.run(['./verify', out, '16'], capture_output=True, text=True)
    ok = 'PASS' in r.stdout
    print('%-28s -> %s' % (tag, 'PASS' if ok else 'rejected'))
    os.remove(out)
    return ok
assert run(a, 'original') is True
bad = 0
m = len(a) // 2
bad += run(a[:m] + [a[m] + 1] + a[m+1:], 'term +1 (middle)')
bad += run(a[:m] + [a[m] - 1] + a[m+1:], 'term -1 (middle)')
bad += run(a[:m] + a[m+1:], 'delete middle term')
bad += run(a[:m] + [a[m] + 1, a[m] + 2] + a[m+2:] if a[m]+2 < a[m+1] else a, 'replace by two others')
bad += run(a[:-1] + [a[-1] + 1], 'last term +1')
bad += run(a[:-1] + [a[-1] - 1] if a[-1]-1 > a[-2] else a[:-1] + [a[-1]+2], 'last term -1')
bad += run([0, 5] + a[2:], 'wrong seed')
gapc = next(c for c in range(a[m] + 1, a[m + 1]))
bad += run(a[:m+1] + [gapc] + a[m+1:], 'insert omitted integer')
print('negative controls accepted:', bad)

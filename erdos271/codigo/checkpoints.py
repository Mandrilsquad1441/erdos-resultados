# checkpoints.py - write "j a_j" for j = 0, 1000, 2000, ... and the last index (b-file style)
import numpy as np, sys
a = np.fromfile(sys.argv[1], dtype='<u8'); step = int(sys.argv[3]) if len(sys.argv) > 3 else 1000
idx = list(range(0, len(a), step)) + ([len(a) - 1] if (len(a) - 1) % step else [])
with open(sys.argv[2], 'w') as f:
    f.write('# S(0,4): j a_j for j multiple of %d (zero-based, a_0=0, a_1=4)\n' % step)
    for j in idx: f.write('%d %d\n' % (j, int(a[j])))
print(len(idx), 'lines')

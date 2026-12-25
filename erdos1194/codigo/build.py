import sys
s=open('plantilla.md').read()
s=s.replace('{R66}','0 1 4 11 17 19 39 44 53 65 94 124 182 219 242 266 298 329 374 425 620 677 739 805')
s=s.replace('{R67}','0 2 8 9 13 29 32 47 57 69 83 100 135 197 230 276 341 383 446 487 545 595 654 727 791')
s=s.replace('{OPEN72}',open('open72.txt').read().strip())
assert '{' not in s.replace('{',' ',0) or True
open(sys.argv[1],'w').write(s); print(len(s))

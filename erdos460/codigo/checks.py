# Resumen de comprobaciones (lee las salidas de los programas A..F).
import numpy as np
ra=np.fromfile('ra_2e22.bin'); rb=np.load('rb_2e22.npy'); N=len(ra)-1
print('1. A vs B, todo 2<=n<=%d: max|R_A-R_B| = %.3e' % (N, np.abs(ra[2:]-rb[2:]).max()))
for k in range(13,22):
    lo=1<<k; hi=(1<<(k+1))-1; a=ra[lo:hi+1]; b=rb[lo:hi+1]
    ia=np.argsort(a,kind='stable')[:2]; ib=np.argsort(b,kind='stable')[:2]
    assert ia[0]==ib[0]
    print('   k=%d argmin A=%d B=%d  min=%.12f  hueco al segundo=%.3e' % (k, lo+ia[0], lo+ib[0], a[ia[0]], a[ia[1]]-a[ia[0]]))
c=np.loadtxt('lit_rough.txt'); n=c[:,0].astype(int)
d=np.loadtxt('d_range_5e4.txt'); dn={int(r[0]):r for r in d}
print('2. C literal (fracciones, mcd) vs A, n<=%d: %.3e' % (n.max(), np.abs(c[:,1]-ra[n]).max()))
print('   C literal vs D (totales B y A), n<=%d: %.3e %.3e' % (n.max(), max(abs(c[i,2]-dn[int(c[i,0])][2]) for i in range(len(c))), max(abs(c[i,3]-dn[int(c[i,0])][3]) for i in range(len(c)))))
dd=d[:,0].astype(int)
print('3. D (greedy) parte rugosa vs A, n<=50000: %.3e (conv B) %.3e (conv A)' % (np.abs(d[:,1]-ra[dd]).max(), np.abs(d[:,4]-ra[dd]).max()))
lbB=np.fromfile('lbB_5e4.bin'); lbA=np.fromfile('lbA_5e4.bin')
print('4. cota E (T=1000) <= S exacto (D) para todo n<=50000: min(S-LB) = %.3e (B) %.3e (A)' % ((d[:,2]-lbB[dd]).min(), (d[:,3]-lbA[dd]).min()))
lbB=np.fromfile('lbB_2e22.bin'); lbA=np.fromfile('lbA_2e22.bin')
w=1e9; wa=1e9; dr=0; m=0
for line in open('d_muestra.txt'):
    kv=dict(t.split('=') for t in line.split()); x=int(kv['n']); m+=1
    w=min(w,float(kv['totalB'])-lbB[x]); wa=min(wa,float(kv['totalA'])-lbA[x]); dr=max(dr,abs(float(kv['roughB'])-ra[x]),abs(float(kv['roughA'])-ra[x]))
print('5. muestra aleatoria (semilla 460) de %d n en [65536,4194303]: min(S-LB)= %.4f (B) %.4f (A); max|rugosa_D - R_A| = %.3e' % (m,w,wa,dr))
F={}
for line in open('f_argmins.txt'):
    kv=dict(t.split('=') for t in line.split()); F[int(kv['n'])]=kv
mx=0
for line in open('tot_min_2e22.txt'):
    t=line.split(); conv=t[3].split('=')[1]; val=float(t[4].split('=')[1]); x=int(t[6].split("=")[1])
    if int(t[1].split("=")[1])<16: continue
    fv=float(F[x]['total'+conv]); mx=max(mx,abs(fv-val))
for k in range(16,22):
    lo=1<<k; hi=(1<<(k+1))-1; x=lo+int(np.argmin(ra[lo:hi+1])); mx=max(mx,abs(float(F[x]['roughB'])-ra[x]))
print('6. F (Python, fsum) vs D/A en los 18 minimizadores nuevos: max diferencia %.3e' % mx)

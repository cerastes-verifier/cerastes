import sys,re
C=sys.argv[1]
def load(n): return open(C+'/'+n+'.vpr').read().rstrip('\n').split('\n')
def out(name,lines): open(C+'/'+name+'.vpr','w').write('\n'.join(lines)+'\n')
P=re.compile(r'^(\s+)assert !\(\(perm\((t__\d+)\.v_int\) != write\) \|\| \(perm\(t__\d+\.d_int\) != write\)\)$')
def toacc(l):
    m=P.match(l)
    return f'{m[1]}assert acc({m[2]}.v_int) && acc({m[2]}.d_int)' if m else l
for n in ['w8_writes_only','w8_pass','w8_wrong','w8_unwritten','w4_pass','w4_wrong','w4_unwritten']:
    s=load(n)
    k=sum(1 for l in s if P.match(l)); print(n,k)
    out(n+'_acc',[toacc(l) for l in s])
    out(n+'_np',[l for l in s if not P.match(l)])

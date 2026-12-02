import subprocess,re,sys
base=subprocess.check_output(['git','show','8ae0d0f2:src/backend/encode.cpp']).decode().split('\n')
new=subprocess.check_output(['git','show','refs/tmp/e1e2f-j3q:src/backend/encode.cpp']).decode().split('\n')
assert len(base)==len(new)
diff=[i for i in range(len(base)) if base[i]!=new[i]]
ok=True
for i in diff:
    b,n=base[i],new[i]
    swapped=False
    for tok in ('M8','M4.5e4'):
        if n.replace(tok,'M4.5e2',1)==b: swapped=True
    # token inside a string literal: an odd number of unescaped quotes before it
    pos=b.index('M4.5e2')
    pre=re.sub(r'\\.','',b[:pos])
    inlit = pre.count('"')%2==1
    if not (swapped and inlit and not b.strip().startswith('//')): ok=False; print('BAD',i+1)
print('changed lines',len(diff),'all token-only in a literal:',ok)
left=[i+1 for i,l in enumerate(new) if 'M4.5e2' in l]
stays=[178,180,182,5758,8136,10009,10032,10043,12610,12936,13535,13605,13738,13950,15292,17005,18782,20821,20848,20871,21116,21204,29269]
two=[2303,8232,8234,13792,13807,14551,14552]
norow=[1569,1728,2433,4987,14023,14567]
com=[4973,8048,10341,12911,13055,14523,14650,14686,15008,15102,16416,16889,18897]
exp=sorted(stays+two+norow+com)
print('remaining',len(left),'expected',len(exp),'equal:',left==exp, len(stays),len(two),len(norow),len(com))
if left!=exp: print(set(left)^set(exp))

import re,sys
# list or neutralize give-back blocks / head unfolds.  mut.py list f.vpr | mut.py give f.vpr k out | mut.py headdrop f.vpr out | mut.py headbehind f.vpr out
def gives(L):
    return [i for i,l in enumerate(L) if re.search(r'if \(perm\(acc\(PW_\w+\(w_c_\d+\), write\) --\*',l)]
def heads(L):
    # unfolds between `w_p_N := v` and the test's goto
    out=[]
    for i,l in enumerate(L):
        if re.match(r'\s*w_p_\d+ := v_',l):
            j=i+1; blk=[]
            while j<len(L) and not re.search(r'goto l_brk__',L[j]):
                if re.search(r'^\s*unfold acc\(PL_',L[j]): blk.append(j-1)
                j+=1
            out.append((blk,j))
    return out
cmd,f=sys.argv[1:3]
L=open(f).read().split('\n')
if cmd=='list':
    print(f.split('/')[-1], 'gives', [(i+1, re.search(r'w_c_\d+',L[i]).group()) for i in gives(L)], 'heads', [( [x+1 for x in b], j+1) for b,j in heads(L)])
elif cmd=='give':
    k=int(sys.argv[3]); i=gives(L)[k]
    L[i]=re.sub(r'if \((.*)\) \{$',r'if (false && (\1)) {',L[i]); open(sys.argv[4],'w').write('\n'.join(L))
elif cmd=='headdrop':
    for b,j in heads(L):
        for i in b: L[i]=re.sub(r'if \((.*)\) \{$',r'if (false && (\1)) {',L[i])
    open(sys.argv[3],'w').write('\n'.join(L))
elif cmd=='headbehind':
    for b,j in heads(L):
        t=[]
        for i in b:
            t.append(' '.join(x.strip() for x in L[i:i+3])); L[i]=L[i+1]=L[i+2]=''
        assert L[j+1].strip()=='}'
        L[j+1]+=' '+' '.join(t)
    open(sys.argv[3],'w').write('\n'.join(L))

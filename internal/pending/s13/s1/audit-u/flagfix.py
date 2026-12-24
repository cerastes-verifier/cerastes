# flagfix.py <in.vpr> <out.vpr>: the flag conjunct (perm of the flag cell, then the flag) behind each `perm(V) > none` of an item-18 guard
import sys,re
ls=open(sys.argv[1]).read().split('\n'); n=0
for i,l in enumerate(ls):
    if l.strip().startswith('if (') and i+1<len(ls) and re.search(r'unfold acc\(PL_\w+\(loc\(',ls[i+1]):
        out='';pos=0
        while True:
            k=l.find('(perm(loc(member(',pos)
            if k<0: break
            # the cell up to the matching ')'
            d=0;j=k+5
            while True:
                if l[j]=='(': d+=1
                if l[j]==')':
                    d-=1
                    if d==0: break
                j+=1
            cell=l[k+6:j]
            if l[j+1:].startswith(' > none)'):
                e=j+1+len(' > none)'); m=re.match(r'(.*)\.v_(\w+)$',cell); f=f'{m.group(1)}.d_{m.group(2)}'
                new=f'({l[k:e]} && ((perm({f}) > none) && {f}))'
                l=l[:k]+new+l[e:]; pos=k+len(new); n+=1
            else: pos=j
        ls[i]=l
open(sys.argv[2],'w').write('\n'.join(ls)); print('conjuncts added:',n)

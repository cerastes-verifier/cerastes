import sys,re,collections
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
byexpr={e:(s,d) for i,s,e,d in rows}
others=['g_pi','g_pci','g_ps','g_pfn','g_pv']
def cls(x,o):
    """NPC if the result is the other arm's type; 'no' if void* (or qualified); 'rej' if rejected"""
    if x.startswith('REJECT'): return 'rej'
    if x.startswith(('HANG','CRASH')): return x[:5]
    m=re.match(r'\{(.*)\} size',x)
    t=m.group(1)
    other={'g_pi':'int*','g_pci':'const int*','g_ps':'struct S*' if lang=='c' else 'struct S*','g_pfn':'int (*)(int)','g_pv':'void*'}[o]
    if t==other: return 'NPC' if o!='g_pv' else 'void*'
    return t
spell=[]
seen=set()
for i,s,e,d in rows:
    m=re.match(r'g_c \? (.*) : (g_pi|g_pci|g_ps|g_pfn|g_pv)$',e)
    if s=='null arm' and m and m.group(1) not in others and m.group(1) not in seen:
        seen.add(m.group(1)); spell.append(m.group(1))
table=collections.OrderedDict()
for x in spell:
    outcome=collections.OrderedDict()
    for o in others[:4]:
        for cond,a,b in (('g_c',x,o),('g_c',o,x),('1',x,o),('0',o,x)):
            k='%s ? %s : %s'%(cond,a,b)
            if k not in byexpr: continue
            d=byexpr[k][1]
            outcome.setdefault(o,set()).add(tuple(cls(v,o) for v in d))
    table[x]=outcome
def summary(oc):
    flat=set()
    for o,v in oc.items():
        for t in v:
            flat.add(tuple('NPC' if y=='NPC' else ('rej' if y=='rej' else 'no') for y in t))
    return flat
groups=collections.defaultdict(list)
for x,oc in table.items():
    groups[frozenset(summary(oc))].append(x)
for k,v in sorted(groups.items(),key=lambda kv:-len(kv[1])):
    print('fe/gcc/clang', ' or '.join('/'.join(t) for t in sorted(k)), ':', len(v))
    print('     ', ' ;  '.join(v))

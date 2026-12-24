import importlib.util, re, sys, json, time, collections
from pathlib import Path
S=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1')
def load(name, d):
    # each lint with its own helper modules
    p=d/'lint_viper.py'
    sys.path.insert(0,str(d))
    for k in list(sys.modules):
        f=getattr(sys.modules[k],'__file__',None)
        if f and '/scripts/' in f and k!='__main__': del sys.modules[k]
    spec=importlib.util.spec_from_file_location(name,p); m=importlib.util.module_from_spec(spec); sys.modules[name]=m; spec.loader.exec_module(m)
    sys.path.pop(0)
    return m
NEW=load('lint_new',S/'v3-wt/scripts'); BASE=load('lint_base',S/'c1-wt/scripts')
def read(p): return Path(p).read_text(), Path(str(p)+'.map').read_text()
def remap(mt, pos):
    """map text with old line -> new line (None: entry dropped)"""
    head=[];body=[]
    for e in mt.split('\n'):
        f=e.split('\t')
        if f[0].isdigit():
            n=pos.get(int(f[0]))
            if n is None: continue
            f[0]=str(n); body.append((n,'\t'.join(f)))
        elif e: head.append(e)
    body.sort(key=lambda z:z[0])
    return '\n'.join(head+[b for _n,b in body])+'\n'
def order(ls, mt, idx):
    """new text of the lines ls[i] for i in idx (0-based, or a str: a new line)"""
    new=[];pos={}
    for k,i in enumerate(idx):
        if isinstance(i,str): new.append(i)
        else:
            new.append(ls[i]); pos.setdefault(i+1,k+1)
    return '\n'.join(new), remap(mt,pos)
def dup(ls,mt,idx):
    """as order, but a line taken twice has its map entries twice"""
    new=[];ents=collections.defaultdict(list);head=[]
    for e in mt.split('\n'):
        f=e.split('\t')
        if f[0].isdigit(): ents[int(f[0])].append(f[1:])
        elif e: head.append(e)
    body=[]
    for k,i in enumerate(idx):
        if isinstance(i,str): new.append(i); continue
        new.append(ls[i])
        for f in ents.get(i+1,[]): body.append('\t'.join([str(k+1)]+f))
    return '\n'.join(new),'\n'.join(head+body)+'\n'
def L(mod,t,m): 
    try: return mod.lint_vpr(t,m,'F','F.map')
    except Exception as x: return ['EXC '+repr(x)]
UNF=re.compile(r"^(?P<ind>\s*)unfold acc\((?P<q>PL_\w+__[0-9]+)\((?P<v>loc\(member\(.+, [0-9]+\), 0\)\.v_ptr_struct_\w+)\), write\)$")
VUNF=re.compile(r"^(?P<ind>\s*)unfold acc\((?P<q>PL_\w+__[0-9]+)\((?P<v>v_[\w$]+)\), write\)$")
def blocks(ls, rx=UNF):
    return [(i-1,m) for i,l in enumerate(ls) if (m:=rx.match(l)) and ls[i-1].lstrip().startswith('if (') and ls[i+1].strip()=='}']

# the nested bodies of the two NOTE programs against a root fold of the same predicate of another file, rows as text with the pointer replaced
import re,sys,glob
from pathlib import Path
sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/tools')
import unnest as U
S=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1'); N=S/'il-analyst/w-vpr'; B=S/'base/vpr'
def bodies(root,rel):
    L=(root/rel).read_text().split('\n'); f=U.File(L,U.read_map(Path(str(root/rel)+'.map')))
    fo=[]; U.find_folds(U.parse(L),fo); out=[]
    for n,sib,at in fo:
        m=U.ROOT_HEAD.match(n.text); sites=U.root_sites(f,sib,at,m.group(2))
        out.append((f,U.read_body(f,n.kids,m.group(2),m.group(1),0,[s for s,_ in sites])))
    return out
def canon(f,b):
    t=[x.replace(b.ptr,'@') for x,_ in b.items]
    t=[re.sub(r'(PL_[a-z]+)__\d+',r'\1',re.sub(r'struct_\d+_',r'struct_',x)) for x in t]
    cats=[[r[1] for r in f.msgs(i)] for _,i in b.items]
    return t,cats
lib={}
for rel in ['tests/memory/own_nodes_folders.c.c23.vpr','tests/memory/negative/own_nodes_folders_main_leaks.c.c23.vpr','tests/memory/negative/own_nodes_folder_wrap_shared_sub.c.c23.vpr','tests/memory/own_nodes_folder_two_items.c.c23.vpr']:
    if not (B/rel).exists(): print('no',rel); continue
    for f,b in bodies(B,rel): lib.setdefault(re.sub(r'__\d+','',b.pred),set()).add(repr(canon(f,b)))
print({k:len(v) for k,v in lib.items()})
for rel in ['tests/memory/own_nodes_folder_wrap.c.c23.vpr','tests/memory/own_nodes_folder_add.c.c23.vpr','tests/memory/negative/own_nodes_folder_add_drops_list.c.c23.vpr','tests/memory/negative/own_nodes_folder_wrap_shared_sub.c.c23.vpr']:
    for f,b in bodies(N,rel):
        def rec(b,l):
            for c in b.kids:
                k=re.sub(r'__\d+','',c.pred); print(rel,l,c.pred,c.arg, 'equal to a base root fold' if repr(canon(f,c)) in lib.get(k,()) else 'DIFFERENT')
                rec(c,l+1)
        rec(b,1)

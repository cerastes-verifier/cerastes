"""Part V's must-fail tests: the check-row shapes of their v3 Viper that f2's regeneration does not have, and whether each is an old shape over a longer path. No Silicon."""
import sys,re,collections,random
from pathlib import Path
W=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13'); S=W/'build/s13/s1'
sys.path.insert(0,str(W/'scripts'))
import viper_mutate as vm
import run_tests as rt
T=S/'v3-wt'
tests=sorted((T/'tests/memory/negative').glob('own_via_*.c'))+[T/'tests/memory/negative/own_list_strict_owner_direct_leak.c']
old=vm.known_shapes(S/'f2/vpr')
PATH=re.compile(r"loc\(member\(N, 0\), 0\)\.N\b")
def collapse(s):
    while True:
        t=PATH.sub('N',s)
        if t==s: return s
        s=t
oldc={collapse(s) for s in old}
rows_all=[];rows_new={};files=0;skipped=[];exp_mut=[];exp_new=set();exp_groups=set()
for t in tests:
    rel=str(t.relative_to(T))
    found=False
    for mode in ('c23','c++20'):
        p=S/'v3/vpr'/f'{rel}.{mode}.vpr'
        if not p.is_file(): continue
        found=True; files+=1
        lines=p.read_text().split('\n')
        for n,l in enumerate(lines,1):
            if vm.ROW_KEYWORD_RE.match(l):
                rows_all.append(l)
                s=vm.shape(l)
                if s not in old: rows_new.setdefault(s,[]).append((t.name,mode,n))
        # the tool's own selection: mutants of the rows at the lines the test expects
        head=t.read_text()
        exp={(rel,int(x)) for x in re.findall(r"^// expect: error \S+ @ L(\d+)",head,re.M)}
        mr=vm.parse_map(Path(str(p)+'.map').read_text())
        mr=[vm.MapRow(r.vpr_line,r.viper_id,r.category,rel if r.file.endswith(rel) else r.file,r.line,r.reason) for r in mr]
        for m in vm.generate(lines,vm.check_rows(lines,mr,exp,rel)):
            exp_mut.append(m)
            key=vm.row_key(m.cls,lines[m.line-1].strip())
            exp_groups.add(key)
            if key[2] not in old: exp_new.add(key)
    if not found: skipped.append(t.name)
print('tests',len(tests),'vpr files',files,'without Viper (rejections)',len(skipped))
print('skipped:',' '.join(x[:-2] for x in skipped))
print('check-row lines',len(rows_all),'distinct new shapes (all rows)',len(rows_new))
left={s:v for s,v in rows_new.items() if collapse(s) not in oldc}
print('new shapes that are NOT an old shape over a longer path:',len(left))
for s,v in left.items(): print('  ',v[0],len(v),s[:600])
print('expected-line mutants',len(exp_mut),'(class,shape) groups',len(exp_groups),'NEW groups',len(exp_new),'NEW after folding paths',sum(1 for k in exp_new if collapse(k[2]) not in oldc))
print('by keyword, new shapes:',dict(collections.Counter(s.split(' ')[0] for s in rows_new)))

# a second folding: a row's KIND is what it asserts, not the path condition it stands under nor the company it keeps in a contract
def parts(s):
    kw,body=s.split(' ',1)
    body=collapse(body)
    if kw=='assert':
        a=vm.top_level(body,'==>')
        if a: body=body[a[-1]+5:]
        return [vm.unwrap(body)]
    out=[]
    def walk(x):
        x=vm.unwrap(x)
        a=vm.top_level(x,'==>')
        if a: x=vm.unwrap(x[a[-1]+5:])
        c=vm.split_chain(x,'&&')
        if len(c)>1:
            for y in c: walk(y)
        else: out.append(x)
    walk(body)
    return out
oldp=set()
for s in old:
    if ' ' in s: oldp.update(parts(s))
rest={}
for s,v in left.items():
    miss=[p for p in parts(s) if p not in oldp]
    for p in miss: rest.setdefault(p,[]).append((v[0],s.split(' ')[0]))
print('--- after dropping path conditions (assert) and splitting contract clauses into conjuncts: parts that f2 has nowhere:',len(rest))
for p,v in rest.items(): print('  ',v[0],len(v),p[:400])

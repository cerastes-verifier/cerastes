import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
C2=load('lint_c2',S/'c2-wt/scripts'); V=S/'audit-r2/vpr'; R=S/'v3/vpr/tests/memory'
FX=S/'c2-wt/scripts/testdata/predicates/lemma_entry_snapshot.vpr'; t,mt=read(FX); ls=t.split('\n'); at=next(i for i,l in enumerate(ls) if l.startswith('  eb_1 := ')); leaf=ls[at].split(':= ')[1]
i0='loc(member(%s, 1), 0).v_int'%leaf
M={'store':f'null {leaf} := {leaf}','store behind the read':f'{leaf} {leaf} := {leaf}','store int':f'null {i0} := 3 t__0 := {leaf}','goto':f'null goto l_end t__0 := {leaf}','assert':f'null assert true t__0 := {leaf}','two reads':f'{leaf} {leaf}'}
def run(tag):
    print(tag,{k:len(L(C2,'\n'.join(ls[:at]+['  eb_1 := '+v]+ls[at+1:]),mt)) for k,v in M.items()})
    fs=[p for p in list(R.glob('own_via_lemma*.vpr'))+list(R.glob('negative/own_via_lemma*.vpr'))+list(V.glob('l[2678]_*.v3.vpr'))]
    print('  emitted files',len(fs),'problems',sum(len(L(C2,*read(p))) for p in fs))
run('c2 as it stands')
# prototype: the value is one place read, or a conditional of null and place reads: every character is inside brackets but `<name>.<field>`, `null`, ` ? `, ` : ` and one outer pair
ok=C2.lemma_entry_snapshot_ok
READ=re.compile(r"(?:null|loc\([^:?]*\)\.v_ptr_\w+|[A-Za-z_]\w*\.v_ptr_\w+)")
def flat(x):
    d=0;o=''
    for c in x:
        if c in '([': 
            if d==0: o+='('
            d+=1
        elif c in ')]':
            d-=1
            if d==0: o+=')'
        elif d==0: o+=c
    return o
def one(x):
    x=C2._strip_outer_parens(x.strip()); f=flat(x)
    a=r"(?:null|(?:loc\(\)|[A-Za-z_]\w*)\.v_ptr_\w+|\(\))"
    return re.fullmatch(rf"{a}|\(\) \? {a} : {a}",f) is not None
def strict(src,d,n): 
    m=C2.LEMMA_EB_ASSIGN_RE.match(src.code[n-1]); return ok(src,d,n) and one(m.group('rhs'))
C2.lemma_entry_snapshot_ok=strict; run('with a whole-line value')

# the fix of R2-1 (c2): emitted files; then each mutant in the lemma (c2, v3), and the same text as an ordinary method (its marker `C/C++ function`) judged by v3's lint
import sys; sys.path.insert(0,'/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2')
from mu import *
C2=load('lint_c2',S/'c2-wt/scripts'); V=S/'audit-r2/vpr'; R=S/'v3/vpr/tests/memory'
fs=[R/'own_via_lemma_holder.c.c23.vpr',R/'own_via_lemma_holder.c.c++20.vpr',R/'negative/own_via_lemma_holder_check_wrong.c.c23.vpr',R/'negative/own_via_lemma_holder_check_wrong.c.c++20.vpr']+sorted(V.glob('l[12678]_*.v3.vpr'))
for f in fs:
    t,m=read(f); r=L(C2,t,m); print('emitted',f.name,'c2',len(r),'v3',len(L(NEW,t,m)),'eb lines',len(re.findall(r'^\s+eb_\d+ :=',t,re.M)),[x[:110] for x in r if 'an assignment' in x][:2])
FX=S/'c2-wt/scripts/testdata/predicates/lemma_entry_snapshot.vpr'; t,mt=read(FX); ls=t.split('\n')
print('fixture = v3 output',t==(R/'own_via_lemma_holder.c.c23.vpr').read_text(),'c2',len(L(C2,t,mt)))
at=next(i for i,l in enumerate(ls) if l.startswith('  eb_1 := ')); leaf=ls[at].split(':= ')[1]; A=list(range(len(ls))); cp=ls.index('  v_s__0 := p_s__0'); dec=ls.index('  var eb_1: Ref')
def fn(x): return x.replace('// C/C++ lemma `','// C/C++ function `')
print('as an ordinary method: v3',len(L(NEW,fn(t),mt)),[x[:200] for x in L(NEW,fn(t),mt)][:2])
rows=[]
def mu(d,nt,nm):
    a=L(C2,nt,nm); b=L(NEW,fn(nt),nm); rows.append((d,len(a),len(b)))
    print(('ACC' if not a else 'ref'),'| ordinary',('ACC' if not b else 'ref'),'|',d,'|',(re.sub(r'F:\d+: ','',a[0])[:110] if a else ''))
def val(d,v): x=list(ls); x[at]='  eb_1 := '+v; mu('value '+d,'\n'.join(x),mt)
for d,v in (('null','null'),('formal','p_s__0'),('other member','loc(member(p_s__0, 1), 0).v_ptr_struct_0_node'),('member 9',"loc(member(p_s__0, 9), 0).v_ptr_struct_0_node"),('through the copy','loc(member(v_s__0, 0), 0).v_ptr_struct_0_node'),('second node (not read by the contract)',f'loc(member({leaf}, 0), 0).v_ptr_struct_0_node'),('field of null','null.v_ptr_struct_0_node'),('unset temporary','t__0.v_ptr_struct_0_node'),('itself','loc(member(eb_1, 0), 0).v_ptr_struct_0_node'),('undeclared','zz.v_ptr_struct_0_node'),('other pointer type','loc(member(p_s__0, 0), 0).v_ptr_int'),
    ('conditional',f'(p_s__0 != null) ? {leaf} : null'),('conditional on the heap',f'(loc(member(p_s__0, 0), 0).d_ptr_struct_0_node) ? {leaf} : null'),('conditional, an arm a variable',f'(p_s__0 != null) ? {leaf} : p_s__0'),('old',f'old({leaf})'),('unfolding',f'unfolding acc(PL_node__0({leaf}), write) in {leaf}'),
    ('+ inhale',f'null inhale false t__0 := {leaf}'),('+ assume',f'null assume false eb_1 := {leaf}'),('+ store',f'null {leaf} := {leaf}'),('+ store int',f'null loc(member({leaf}, 1), 0).v_int := 3 t__0 := {leaf}'),('+ exhale',f'null exhale acc({leaf}) t__0 := {leaf}'),('+ goto',f'null goto l_end t__0 := {leaf}'),('; store',f'{leaf}; {leaf} := null'),('+ call',f'null f_head_small__1(p_s__0) t__0 := {leaf}')): val(d,v)
# the same second statements behind the older targets, in v3 and c2 alike
for tg in ('t__0','v_s__0'):
    x=list(ls); i=next(i for i,l in enumerate(ls) if l.startswith(f'  {tg} := ')); x[i]=f'  {tg} := null {leaf} := {leaf}'; mu(f'older target {tg} + store','\n'.join(x),mt)
def place(d,idx): mu('place '+d,*dup(ls,mt,idx))
rest=A[:at]+A[at+1:]
place('before the copy',[i for i in rest if i<cp]+[at]+[i for i in rest if i>=cp])
x=[i for i in rest if i<cp]+['  eb_1 := loc(member(v_s__0, 0), 0).v_ptr_struct_0_node']+[i for i in rest if i>=cp]; place('before the copy, through the unset copy',x)
place('before its declaration',[i for i in rest if i<dec]+[at]+[i for i in rest if i>=dec])
end=next(i for i in range(at,len(ls)) if ls[i]=='}')
acc=[]
for k in range(at+1,end+1):
    nt,nm=dup(ls,mt,[i for i in rest if i<=k]+[at]+[i for i in rest if i>k]); r=L(C2,nt,nm)
    if not r: acc.append((k+1,ls[k][:80]))
print('later places',end-at,'accepted by c2',acc)
place('twice',A[:at+1]+[at]+A[at+1:]); place('second assignment later',A[:at+4]+['  eb_1 := null']+A[at+4:]); place('second on the same line',A[:at]+[f'  eb_1 := null eb_1 := {leaf}']+A[at+1:]); place('dropped',rest)
place('new eb_2 behind it',A[:dec+1]+['  var eb_2: Ref']+A[dec+1:at+1]+[f'  eb_2 := loc(member(eb_1, 0), 0).v_ptr_struct_0_node']+A[at+1:])
place('new eb_2 reads eb_1 before it is written',A[:dec+1]+['  var eb_2: Ref']+A[dec+1:at]+[f'  eb_2 := loc(member(eb_1, 0), 0).v_ptr_struct_0_node']+A[at:])
place('var of another type in the prelude',A[:dec]+['  var eb_1: Int']+A[dec+1:]); place('declared twice',A[:dec]+['  var eb_1: Ref']+A[dec:])
place('var with a statement in the prelude',A[:dec+1]+['  var zz__9: Ref assume false']+A[dec+1:]); place('copy of another formal, then the snapshot',A[:cp]+['  v_s__0 := p_q__0']+A[cp+1:])
wf=next((i for i,l in enumerate(ls) if re.match(r'method f_head_small__1__wf',l)),None); b=next(i for i in range(wf,len(ls)) if ls[i]=='{'); place('in the __wf method',A[:b+1]+['  var eb_1: Ref',f'  eb_1 := {leaf}']+A[b+1:])
print('c2 accepts but an ordinary method is refused:',[d for d,a,b in rows if not a and b])

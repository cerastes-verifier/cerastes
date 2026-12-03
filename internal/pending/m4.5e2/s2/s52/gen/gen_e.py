import sys; sys.path.insert(0,'build/m4.5e2/s52/gen')
from lib import *
from gen_a import conj, rows_atom
OUT='build/m4.5e2/s52/e/'
P,N='p_p__0','p_n__1'
def INTR(i): return f"((-2147483648) <= {i}) && ({i} <= 2147483647)"
def cond(P,q,N): return f"(((block_of(loc(block_of({P}), {q})) == block_of({P})) && (offset_of({P}) <= offset_of(loc(block_of({P}), {q})))) && (offset_of(loc(block_of({P}), {q})) < (offset_of({P}) + {N})))"
def val(P,q,N): return f"({cond(P,q,N)} ? loc(block_of({P}), {q}).v_int : 0)"
def G(i,M): return f"(0 <= {i}) && ({i} < {M})"
def ro_atom(P,N,A):
    # reads_range(p, n) with amount A: as same_root.vpr emits it
    sh=shape(P,'0',N)
    r=sh+[Q(P,'0',N,f"acc({cell(P)}.v_int, {A})"),Q(P,'0',N,f"acc({cell(P)}.d_int, {A})")]+atom_rest(P,'0',N)+[f"acc(lvloc(block_of({P})).lv, {A})"]
    return r
def rows_ro(P,N,A,ind='',guarded=False):
    L=[ind+"assert "+Q(P,'0',N,f"acc({cell(P)}.v_int, {A})"),ind+"assert "+Q(P,'0',N,f"acc({cell(P)}.d_int, {A})"),ind+"assert "+conj(shape(P,'0',N))]
    r=atom_rest(P,'0',N)
    if guarded:
        r=[r[0], r[1].replace("==> ((",f"==> ({cell(P)}.d_int ==> ((",1)+")"]
    L+=[ind+"assert "+q for q in r]
    L.append(ind+f"assert perm(lvloc(block_of({P})).lv) >= {A}")
    return L
def amt_real(P,N):
    # the amount a reads_range call lends, as the emitted caller of same_root.c writes it (min over the first slot, halved)
    v=f"perm(loc(block_of({P}), offset_of({P})).v_int)"; d=f"perm(loc(block_of({P}), offset_of({P})).d_int)"; l=f"perm(lvloc(block_of({P})).lv)"
    m=f"(({v} < {d}) ? {v} : {d})"
    return f"(({N} > 0) ? (({m} < {l}) ? {m} : {l}) : {l}) / 2"
def qone(P,N,C1,M,rel):
    # one class, base P + C1: forall q0 :: {loc(block_of(P), q0)}
    i=f"(q0 - offset_of({P}) - {C1})"
    return f"forall q0: Int :: {{ loc(block_of({P}), q0) }} ({INTR(i)}) ==> ((!({G(i,M)})) || {rel('V0',None)})".replace('V0',val(P,'q0',N))
def qtwo(P,N,C1,C2,M,rel,mode='tied'):
    i0=f"(q0 - offset_of({P}) - {C1})"
    i1=f"(q1 - offset_of({P}) - {C2})"
    if mode=='tied':
        ante=f"({INTR(i0)}) && (q1 == (offset_of({P}) + {C2} + {i0}))"; g=G(i0,M)
    elif mode=='drop2':     # the class-2 offset dropped from the tie
        ante=f"({INTR(i0)}) && (q1 == (offset_of({P}) + {i0}))"; g=G(i0,M)
    elif mode=='indep':     # no tie: each class guarded by its own index
        ante=f"({INTR(i0)}) && ({INTR(i1)})"; g=f"({G(i0,M)}) && ({G(i1,M)})"
    return f"forall q0: Int, q1: Int :: {{ loc(block_of({P}), q0), loc(block_of({P}), q1) }} ({ante}) ==> ((!({g})) || {rel(val(P,'q0',N),val(P,'q1',N))})"
REL_EQ=lambda a,b: f"({a} == {b})"
REL_GT=lambda a,b: f"({a} > {b})"
REL_DESC=REL_GT
REL_POS=lambda a,b: f"({a} > 0)"
HVQ=lambda n: [f"// cerastes:domain-ok 0061",f"domain Hvq_{n} {{",f"  function hvq_{n}__p_p__0_pre(s: Int): Int","}"]
def wf_classes(fn,P,N,classes,M):
    # classes: list of (qname, C)
    L=[]
    h=f"hvq_{fn}__p_p__0_pre"
    for qn,C in classes:
        i=f"({qn} - offset_of({P}) - {C})"
        L.append((f"forall {qn}: Int :: {{ {h}({qn}) }} ({INTR(i)}) && ({G(i,M)}) ==> {cond(P,qn,N)}"))
    return L
def method_use(name,classfn,kind,ens_extra,body_kind,n_min=3,M=None,mark_post=False):
    pass

def use1(rel_ens='p1', mark=False):
    # callee: requires reads_range(p, n) && n >= 3 && forall(pos_at, p + 1, n - 1); body: return p[1]
    M=f"({N} - 1)"
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+ro_atom(P,N,'amt_0')+[f"{N} >= 3",qone(P,N,'1',M,REL_POS)]
    ens=[INT('res')]+ro_atom(P,N,'amt_0')+["res > 0"]
    L=lambda x: f"loc(block_of(v_p__0), offset_of(v_p__0) + {x})"
    idx={'p1':'1','p0':'0'}[rel_ens]
    body=["var v_p__0: Ref","var v_n__1: Int","v_p__0 := p_p__0","v_n__1 := p_n__1",
      "assert v_p__0 != null","assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      f"assert !(((offset_of(v_p__0) + {idx}) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + {idx})))",
      f"assert perm({L(idx)}.v_int) > none",f"assert {L(idx)}.d_int",f"res := {L(idx)}.v_int"]
    body+=rows_ro(P,N,'amt_0','')
    body+=["assert res > 0"+("  // ROW" if mark else ""),"goto l_end","assert false","label l_end"]
    return method('f_use1',"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,body)

def caller1(vals=(0,1,2,3), mark=False, use='f_use1', check=True):
    a='v_a__0'
    body=["var v_a__0: Ref","var v_x__1: Int","var t__0: Ref","var t__1: Ref","var t__2: Ref","var t__3: Ref","var t__4: Int","var t__5: Int","var t__6: Perm","var t__7: Int","v_a__0 := alloc_arr_int(4)"]
    for j in range(4):
        t=f"t__{j}"
        body+=[f"assert !(((offset_of({a}) + {j}) < 0) || (len(block_of({a})) <= (offset_of({a}) + {j})))",
               f"{t} := loc(block_of({a}), offset_of({a}) + {j})",
               f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
               f"{t}.v_int := {vals[j]}",f"{t}.d_int := true"]
    if check:
        # CERASTES_CHECK(forall(pos_at, &a[1], 3)): the base &a[1] of a local array (the root with offset 1)
        body.append("assert "+qone(a,'4','1','3',REL_POS))
    body+=["t__4 := 4",f"assert !((t__4 > 0) && ((perm(loc(block_of({a}), offset_of({a})).v_int) == none) || (perm(loc(block_of({a}), offset_of({a})).d_int) == none)))","assert (perm(lvloc(block_of(v_a__0)).lv) > none)","t__6 := "+amt_real(a,'t__4'),"assert none < t__6","assert t__6 < write"]
    body+=rows_ro(a,'t__4','t__6','',guarded=True)
    body.append("assert t__4 >= 3")
    body.append("assert "+qone(a,'t__4','1',"(t__4 - 1)",REL_POS)+("  // ROW" if mark else ""))
    body+=[f"t__7 := {use}({a}, t__4, t__6)","v_x__1 := t__7","res := v_x__1"]
    body+=[f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"assert perm(lvloc(block_of({a})).lv) == write",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"exhale acc(lvloc(block_of({a})).lv)","goto l_end","assert false","label l_end"]
    return method('f_caller',"",[],[INT('res')],body)

def wf1(M_text='(p_n__1 - 1)', mark=False, C='1'):
    fn='f_use1'
    h=f"hvq_{fn}__p_p__0_pre"
    sh=conj(shape(P,'0',N)+[f"{N} >= 3"])
    i=f"(q0 - offset_of({P}) - {C})"
    asr=f"forall q0: Int :: {{ {h}(q0) }} ({INTR(i)}) && ({G(i,M_text)}) ==> {cond(P,'q0',N)}"
    req=["(none < amt_0) && (amt_0 < write)",WFP(P),INT(N),INT('res'),f"forall s: Int :: {{ {h}(s) }} ((-2147483648) <= {h}(s)) && ({h}(s) <= 2147483647)"]
    return method('f_use1__wf',"p_p__0: Ref, p_n__1: Int, amt_0: Perm, res: Int",req,[],[f"assert ({sh}) ==> ({asr})"+("  // ROW" if mark else "")],ret=None)

# ---------- two classes
def use2(ens_val=1, mark=False, mode='tied'):
    M=f"({N} - 1)"
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+ro_atom(P,N,'amt_0')+[f"{N} >= 3",qtwo(P,N,'0','1',M,REL_DESC,mode)]
    ens=[INT('res')]+ro_atom(P,N,'amt_0')+[f"res == {ens_val}"]
    L=lambda x: f"loc(block_of(v_p__0), offset_of(v_p__0) + {x})"
    body=["var v_p__0: Ref","var v_n__1: Int","var x0: Int","var x1: Int","var x2: Int","v_p__0 := p_p__0","v_n__1 := p_n__1",
          "assert v_p__0 != null","assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)"]
    for j in range(3):
        body+=[f"assert !(((offset_of(v_p__0) + {j}) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + {j})))",
               f"assert perm({L(j)}.v_int) > none",f"assert {L(j)}.d_int",f"x{j} := {L(j)}.v_int"]
    body+=["res := ((x0 > x2) ? 1 : 0)"]
    body+=rows_ro(P,N,'amt_0','')
    body+=[f"assert res == {ens_val}"+("  // ROW" if mark else ""),"goto l_end","assert false","label l_end"]
    return method('f_use2',"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,body)

def caller2(vals=(3,2,1,0), mark=False):
    a='v_a__0'
    body=["var v_a__0: Ref","var v_x__1: Int","var t__0: Ref","var t__1: Ref","var t__2: Ref","var t__3: Ref","var t__4: Int","var t__6: Perm","var t__7: Int","v_a__0 := alloc_arr_int(4)"]
    for j in range(4):
        t=f"t__{j}"
        body+=[f"assert !(((offset_of({a}) + {j}) < 0) || (len(block_of({a})) <= (offset_of({a}) + {j})))",
               f"{t} := loc(block_of({a}), offset_of({a}) + {j})",
               f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
               f"{t}.v_int := {vals[j]}",f"{t}.d_int := true"]
    body+=["t__4 := 4",f"assert !((t__4 > 0) && ((perm(loc(block_of({a}), offset_of({a})).v_int) == none) || (perm(loc(block_of({a}), offset_of({a})).d_int) == none)))","assert (perm(lvloc(block_of(v_a__0)).lv) > none)","t__6 := "+amt_real(a,'t__4'),"assert none < t__6","assert t__6 < write"]
    body+=rows_ro(a,'t__4','t__6','',guarded=True)
    body.append("assert t__4 >= 3")
    body.append("assert "+qtwo(a,'t__4','0','1',"(t__4 - 1)",REL_DESC)+("  // ROW" if mark else ""))
    body+=[f"t__7 := f_use2({a}, t__4, t__6)","v_x__1 := t__7","res := v_x__1"]
    body+=[f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"assert perm(lvloc(block_of({a})).lv) == write",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"exhale acc(lvloc(block_of({a})).lv)","goto l_end","assert false","label l_end"]
    return method('f_caller',"",[],[INT('res')],body)

def wf2(mark=False):
    fn='f_use2'; h=f"hvq_{fn}__p_p__0_pre"
    M="(p_n__1 - 1)"
    sh=conj(shape(P,'0',N)+[f"{N} >= 3"])
    asrs=[f"({sh}) ==> ({a})" for a in wf_classes(fn,P,N,[('q0','0'),('q1','1')],M)]
    req=["(none < amt_0) && (amt_0 < write)",WFP(P),INT(N),INT('res'),f"forall s: Int :: {{ {h}(s) }} ((-2147483648) <= {h}(s)) && ({h}(s) <= 2147483647)"]
    return method('f_use2__wf',"p_p__0: Ref, p_n__1: Int, amt_0: Perm, res: Int",req,[],["assert "+a for a in asrs],ret=None)

def touch(mode='tied'):
    # ensures forall(same_at, p, p + 1, n - 1) for a function that does nothing: false in general
    M=f"({N} - 1)"
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+ro_atom(P,N,'amt_0')+[f"{N} >= 3"]
    q=qtwo(P,N,'0','1',M,REL_EQ,mode)
    ens=[INT('res')]+ro_atom(P,N,'amt_0')+[q]
    body=["res := 0"]+rows_ro(P,N,'amt_0','')+["assert "+q+"  // ROW","goto l_end","assert false","label l_end"]
    return method('f_touch',"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,body)

if __name__=='__main__':
    def wr(name,expects,comment,ms,extra_pre=()):
        write_fixture(OUT+name,expects,comment,ms)
    HV1=HVQ('f_use1'); HV2=HVQ('f_use2')
    # the HVQ domains go after the prelude: write_fixture puts methods after prelude, so pass the domain lines as a 'method'
    C1="S52 (e), one class at a base with an offset: cerastes_forall(pos_at, p + 1, n - 1) (item 10)"
    wr('s52_e_forall_offset.vpr',['verified'],[C1+": callee reads p[1] and returns it (> 0 from the instance at q0 = off + 1; the caller's a[0] is 0, so a class starting at slot 0 would not verify); caller proves the fact for &a[1] of a local array as a check and at the call; f__wf frames the class read q0 = off + 1 + i against the atom"],[HV1,use1(),caller1(),wf1()])
    wr('s52_e_forall_offset_read_zero_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: the callee returns p[0] and ensures r > 0: p[0] is not in the class (the class starts at slot off + 1): the postcondition row fails"],[HV1,use1('p0',mark=True)])
    wr('s52_e_forall_offset_caller_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: the caller's a[0] is 0 and a[2] is 0: the call's forall row fails (a[2] is the slot that matters: with a[2] = 2 the same program verifies) (the check before it is omitted so the call row is the first failing row)"],[HV1,use1(),caller1(vals=(0,1,0,3),mark=True,check=False)])
    wr('s52_e_forall_offset_wf_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: f__wf of forall(pos_at, p + 1, n) over reads_range(p, n): the class reads slot off + 1 + i up to off + n, outside the atom"],[HV1,wf1(M_text='p_n__1',mark=True)])
    C2="S52 (e), two classes of ONE root at different offsets: cerastes_forall(gt_at, p, p + 1, n - 1) with gt_at(i, a, b, m) = !(0 <= i && i < m) || a[i] > b[i], binders q0 (class p) and q1 (class p + 1) tied by q1 == off + 1 + (q0 - off)"
    wr('s52_e_two_classes.vpr',['verified'],[C2+"; the callee derives p[0] > p[2] (returns 1) from the instances at (off, off + 1) and (off + 1, off + 2); the caller proves it for the array {3, 2, 1, 0}; f__wf frames both classes"],[HV2,use2(),caller2(),wf2()])
    wr('s52_e_two_classes_post_wrong_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: the callee claims (p[0] > p[2]) is 0 (the facts give 1): the postcondition row fails; this is the twin that would verify if the two classes were independent (see _indep_mutant)"],[HV2,use2(0,mark=True)])
    wr('s52_e_two_classes_caller_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: the caller's array {3, 2, 2, 0} is not descending by one: the call's forall row fails"],[HV2,use2(),caller2((3,2,2,0),mark=True)])
    wr('s52_e_two_classes_ensures_fail.vpr',[('assert:assertion.false',0)],["S52 (e) twin: a function that does nothing ensures forall(same_at, p, p + 1, n - 1) (all neighbours equal): false for an arbitrary array, the return row fails"],[f_ for f_ in [touch()]])
    wr('s52_e_two_classes_drop2_mutant.vpr',['verified'],["S52 (e) MUTANT (must not be what the lowering writes): the class-2 offset dropped from the tie (q1 == off + (q0 - off), i.e. forall(same_at, p, p)): the false ensures of s52_e_two_classes_ensures_fail verifies (a(i) == a(i) is trivial); the twin above is what stops the lowering from writing this"],[touch('drop2')])
    wr('s52_e_two_classes_indep_mutant.vpr',['verified'],["S52 (e) MUTANT: the two classes bound independently (no tie, each guarded by its own index): the false claim (p[0] > p[2]) is 0 of s52_e_two_classes_post_wrong_fail verifies because the precondition is then inconsistent (a(q0) > b(q1) for all pairs, q0 == q1 included)"],[HV2,use2(0,mode='indep')])

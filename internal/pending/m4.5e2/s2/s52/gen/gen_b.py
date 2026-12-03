import sys; sys.path.insert(0,'build/m4.5e2/s52/gen')
from lib import *
from gen_a import conj, rows_atom
OUT='build/m4.5e2/s52/b/'
P,K,N='p_p__0','p_i__1','1'
def get_el(read='i', mark=False, extra=()):
    idx={'i':'v_i__1','next':'(v_i__1 + 1)'}[read]
    req=[INT(K),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,K,N,'amt_0')+list(extra)
    ens=[INT('res')]+atom_clauses(P,K,N,'amt_0')+["res == "+read_value(P,K,N,K)]
    L=f"loc(block_of(v_p__0), offset_of(v_p__0) + {idx})"
    body=["var v_p__0: Ref","var v_i__1: Int","v_p__0 := p_p__0","v_i__1 := p_i__1",
      "assert v_p__0 != null","assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      f"assert !(((offset_of(v_p__0) + {idx}) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + {idx})))",
      f"assert perm({L}.v_int) > none"+("  // ROW" if mark else ""),
      f"assert {L}.d_int",f"res := {L}.v_int"]
    body+=rows_atom(P,K,N,'')
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0","assert res == "+read_value(P,K,N,K),"goto l_end","assert false","label l_end"]
    return method('f_get',"p_p__0: Ref, p_i__1: Int, amt_0: Perm",req,ens,body)
def set_el():
    req=[INT(K),INT('p_v__2'),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,K,N,'amt_0')
    ens=atom_clauses(P,K,N,'amt_0')+[read_value(P,K,N,K)+" == p_v__2"]
    L="loc(block_of(v_p__0), offset_of(v_p__0) + v_i__1)"
    body=["var v_p__0: Ref","var v_i__1: Int","var v_v__2: Int","var t__0: Ref","v_p__0 := p_p__0","v_i__1 := p_i__1","v_v__2 := p_v__2",
      "assert v_p__0 != null","assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      "assert !(((offset_of(v_p__0) + v_i__1) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + v_i__1)))",
      f"t__0 := {L}","assert !((perm(t__0.v_int) != write) || (perm(t__0.d_int) != write))","t__0.v_int := v_v__2","t__0.d_int := true"]
    body+=rows_atom(P,K,N,'')
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0","assert "+read_value(P,K,N,K)+" == p_v__2"]
    return method('f_set',"p_p__0: Ref, p_i__1: Int, p_v__2: Int, amt_0: Perm",req,ens,body,ret=None)
def wf(name,formals,idx,extra_req,vname=None,mark=False):
    c,_=elem_in(P,K,N,idx)
    ante=conj(shape(P,K,N))
    return method(name,formals,["(none < amt_0) && (amt_0 < write)",WFP(P),INT(K)]+extra_req,[],[f"assert ({ante}) ==> {c}"+("  // ROW" if mark else "")],ret=None)
def caller_el(shape_n=4, name='f_caller', setfirst=True, mark=False, lost=False):
    a='v_a__0'
    body=["var v_a__0: Ref","var v_x__1: Int","var t__0: Ref","var t__1: Ref","var t__2: Ref","var t__3: Ref","var t__4: Int","var t__6: Perm","var t__9: Int","var t__10: Perm","var t__11: Int","var t__12: Int","v_a__0 := alloc_arr_int(4)"]
    for j in range(4):
        t=f"t__{j}"
        body+=[f"assert !(((offset_of({a}) + {j}) < 0) || (len(block_of({a})) <= (offset_of({a}) + {j})))",
               f"{t} := loc(block_of({a}), offset_of({a}) + {j})",
               f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
               f"{t}.v_int := {j+1}",f"{t}.d_int := true"]
    def callrows(i,tmpP,tmpidx):
        L=[f"t__9 := {i}",
           "assert "+conj(shape(a,'t__9','1'))+("  // ROW" if mark else ""),
           f"assert perm(lvloc(block_of({a})).lv) > none",
           f"{tmpP} := perm(lvloc(block_of({a})).lv) / 2","assert none < "+tmpP,"assert "+tmpP+" < write"]
        L+=["assert "+q for q in atom_perm(a,'t__9','1')]
        L.append("assert "+atom_rest(a,'t__9','1')[0])
        q=atom_rest(a,'t__9','1')[1]
        q=q.replace("==> ((","==> (loc(block_of(a), k).d_int ==> ((".replace('(a)',f'({a})'),1)+")"
        L.append("assert "+q)
        L.append(f"assert perm(lvloc(block_of({a})).lv) >= {tmpP}")
        return L
    body+=callrows(2,'t__6',None)
    body+=[f"t__11 := 0"]  # placeholder removed below
    body.pop()
    body+=[f"f_set({a}, t__9, 9, t__6)"]
    S=lambda j: f"loc(block_of({a}), offset_of({a}) + {j}).v_int"
    body+=[f"assert {S(2)} == 9", f"assert {S(1)} == 2"]
    body+=callrows(2,'t__10',None)
    body+=[f"t__4 := f_get({a}, t__9, t__10)","v_x__1 := t__4","res := v_x__1"]
    if lost: body.append(f"assert {S(2)} == 9  // ROW")
    else: body+=[f"assert v_x__1 == {S(2)}", f"assert {S(1)} == 2"]
    body+=[f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"assert forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"assert perm(lvloc(block_of({a})).lv) == write",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"exhale acc(lvloc(block_of({a})).lv)","goto l_end","assert false","label l_end"]
    return method(name,"",[],[INT('res')],body)
def caller_i(i,mark,lost=False):
    m=caller_el(mark=mark,lost=lost)
    return [l.replace("t__9 := 2",f"t__9 := {i}") for l in m]
if __name__=='__main__':
    C=["S52 (b): an element atom as the range of one: owns(p[i]) = owns_range(&p[i], 1), bounds [off(p) + i, off(p) + i + 1) (record 0065 item 9)."]
    GW=wf('f_get__wf',"p_p__0: Ref, p_i__1: Int, amt_0: Perm, res: Int",K,[INT('res')])
    SW=wf('f_set__wf',"p_p__0: Ref, p_i__1: Int, p_v__2: Int, amt_0: Perm",K,[INT('p_v__2')])
    write_fixture(OUT+'s52_b_elem_atom.vpr',['verified'],C+["f_get, f_set (a read p[i] in the same clause: ensures r == p[i], p[i] == v), a caller holding int a[4] that calls set(a, 2, 9), asserts a[2] == 9 (the caller uses `ensures p[i] == v` through the interval condition) and a[1] == 2 (the atom takes one slot only), calls get(a, 2) and asserts the result equals a[2] (`ensures r == p[i]`), then gives the whole array up at the scope exit; the __wf methods carry the framing of p[i]. The caller does NOT assert a[2] == 9 after get: get takes the slot in full and its contract does not say the value is kept (see s52_b_value_lost_fail)"],
      [get_el(),set_el(),caller_i(2,False),GW,SW])
    def tw(name,expects,comment,ms): write_fixture(OUT+name,expects,["S52 (b) twin: "+comment],ms)
    tw('s52_b_read_next_fail.vpr',[('assert:assertion.false',0)],"the callee reads p[i + 1] under owns(p[i]) (room is stated, so the bound row holds): the permission row fails",[get_el('next',True,extra=("(offset_of(p_p__0) + p_i__1) + 1 < len(block_of(p_p__0))",))])
    tw('s52_b_wf_read_next_fail.vpr',[('assert:assertion.false',0)],"f__wf: the ensures reads p[i + 1] under owns(p[i]): the framing interval is [off + i, off + i + 1)",[wf('f_get__wf',"p_p__0: Ref, p_i__1: Int, amt_0: Perm, res: Int","(p_i__1 + 1)",[INT('res')],mark=True)])
    tw('s52_b_value_lost_fail.vpr',[('assert:assertion.false',0)],"the caller asserts a[2] == 9 AFTER f_get(a, 2): get owns the slot in full and says nothing about its value afterwards (only r == p[i]), so the value is lost: one error. The same program with owns(*q) on a cell (cell2.c with ensures r == 9) fails the same way, so this is the contract's meaning (full ownership, no old), not the element atom's",[get_el(),set_el(),caller_i(2,False,lost=True)])
    tw('s52_b_caller_past_fail.vpr',[('assert:assertion.false',0)],"the caller asks for element 4 of int a[4] (the shape row of the call: off + 4 + 1 <= len fails)",[get_el(),set_el(),caller_i(4,True)])

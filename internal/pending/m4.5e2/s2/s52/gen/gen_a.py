import sys; sys.path.insert(0,'build/m4.5e2/s52/gen')
from lib import *
OUT='build/m4.5e2/s52/a/'

def conj(xs):
    s = xs[0]
    for x in xs[1:]: s = f"(({s}) && ({x}))"
    return s

def rows_atom(P,K,N, ind='  ', row=False):
    # the row group of an atom (asserts), as base1 writes it for return/entry
    L=[]
    for q in atom_perm(P,K,N): L.append(f"{ind}assert {q}")
    L.append(f"{ind}assert {conj(shape(P,K,N))}")
    for q in atom_rest(P,K,N): L.append(f"{ind}assert {q}")
    return L

def get_method(read='k+i', mark_perm=False, name='f_get', extra=()):
    P,K,N,I='p_p__0','p_k__1','p_n__2','p_i__3'
    idx={'k+i':'(v_k__1 + v_i__3)','below':'(v_k__1 - 1)','past':'(v_k__1 + v_n__2)'}[read]
    req=[INT(K),INT(N),INT(I),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,K,N,'amt_0')+["0 <= p_i__3","p_i__3 < p_n__2"]+list(extra)
    ens=[INT('res')]+atom_clauses(P,K,N,'amt_0')+["res == "+read_value(P,K,N,"(p_k__1 + p_i__3)")]
    L="loc(block_of(v_p__0), offset_of(v_p__0) + "+idx+")"
    body=["var v_p__0: Ref","var v_k__1: Int","var v_n__2: Int","var v_i__3: Int",
      "v_p__0 := p_p__0","v_k__1 := p_k__1","v_n__2 := p_n__2","v_i__3 := p_i__3",
      "assert v_p__0 != null",
      "assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      f"assert !(((offset_of(v_p__0) + {idx}) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + {idx})))"+("  // ROW" if mark_perm=='both' else ""),
      f"assert perm({L}.v_int) > none"+("  // ROW" if mark_perm else ""),
      f"assert {L}.d_int",
      f"res := {L}.v_int"]
    body+=rows_atom(P,K,N,'')
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0",
           "assert res == "+read_value(P,K,N,"(p_k__1 + p_i__3)"),
           "goto l_end","assert false","label l_end"]
    return method(name,"p_p__0: Ref, p_k__1: Int, p_n__2: Int, p_i__3: Int, amt_0: Perm",req,ens,body)

def get_k0():
    # the same builder at k = 0, with base1.vpr's names: for the diff against the emitted f_get__0 (build/m4.5e2/s52/diff-k0.txt)
    P,K,N,I='p_p__0','0','p_n__1','p_i__2'
    req=[INT(N),INT(I),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,K,N,'amt_0')+["0 <= p_i__2","p_i__2 < p_n__1"]
    ens=[INT('res')]+atom_clauses(P,K,N,'amt_0')+["res == "+read_value(P,K,N,"p_i__2")]
    L="loc(block_of(v_p__0), offset_of(v_p__0) + v_i__2)"
    body=["var v_p__0: Ref","var v_n__1: Int","var v_i__2: Int","v_p__0 := p_p__0","v_n__1 := p_n__1","v_i__2 := p_i__2",
      "assert v_p__0 != null","assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      "assert !(((offset_of(v_p__0) + v_i__2) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + v_i__2)))",
      f"assert perm({L}.v_int) > none",f"assert {L}.d_int",f"res := {L}.v_int"]
    body+=rows_atom(P,K,N,'')
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0","assert res == "+read_value(P,K,N,"p_i__2"),"goto l_end","assert false","label l_end"]
    return method('f_get__0',"p_p__0: Ref, p_n__1: Int, p_i__2: Int, amt_0: Perm",req,ens,body)

def get_wf(idx_text, mark=True, name='f_get__wf'):
    P,K,N,I='p_p__0','p_k__1','p_n__2','p_i__3'
    c,_=elem_in(P,K,N,idx_text)
    ante=conj(shape(P,K,N)+["0 <= p_i__3","p_i__3 < p_n__2"])
    req=["(none < amt_0) && (amt_0 < write)",WFP(P),INT(K),INT(N),INT(I),INT('res')]
    return method(name,"p_p__0: Ref, p_k__1: Int, p_n__2: Int, p_i__3: Int, amt_0: Perm, res: Int",req,[],
        [f"assert ({ante}) ==> {c}"+("  // ROW" if mark else "")],ret=None)

def call_rows(tp,tk,tn,tamt,ind='  '):
    # the caller's rows before f_get(tp, tk, tn, i, tamt), as the base1 caller writes them with the offset
    L=[f"{ind}assert {conj(shape(tp,tk,tn))}"]
    return L

def caller_method(n_arg=2, name='f_caller', mark='none'):
    a='v_a__0'
    body=["var v_a__0: Ref","var v_x__1: Int","var t__0: Ref","var t__1: Ref","var t__2: Ref","var t__3: Ref","var t__4: Ref","var t__5: Int","var t__6: Perm","var t__7: Int","var t__8: Int",
          "v_a__0 := alloc_arr_int(4)"]
    for j in range(4):
        t=f"t__{j}"
        body+=[f"assert !(((offset_of({a}) + {j}) < 0) || (len(block_of({a})) <= (offset_of({a}) + {j})))",
               f"{t} := loc(block_of({a}), offset_of({a}) + {j})",
               f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
               f"{t}.v_int := {j+1}",f"{t}.d_int := true"]
    body+=[f"assert !(((offset_of({a}) + 1) < 0) || (len(block_of({a})) < (offset_of({a}) + 1)))",
           f"t__4 := loc(block_of({a}), offset_of({a}) + 1)",
           f"t__5 := {n_arg}","t__8 := 1"]
    sh=conj(shape('t__4','t__8','t__5'))
    body.append(f"assert {sh}"+("  // ROW" if mark=='shape' else ""))
    body+=["assert perm(lvloc(block_of(t__4)).lv) > none",
           "t__6 := perm(lvloc(block_of(t__4)).lv) / 2","assert none < t__6","assert t__6 < write"]
    for q in atom_perm('t__4','t__8','t__5'): body.append("assert "+q)
    body.append("assert "+atom_rest('t__4','t__8','t__5')[0])
    q=atom_rest('t__4','t__8','t__5')[1]
    q=q.replace(f"==> ((", "==> (loc(block_of(t__4), k).d_int ==> ((",1)+")"
    body.append("assert "+q)
    body+=["assert perm(lvloc(block_of(t__4)).lv) >= t__6","assert (0 <= 0) && (0 < t__5)",
           "t__7 := f_get(t__4, t__8, t__5, 0, t__6)","v_x__1 := t__7"]
    # the lent slots come back: slots 0..3 are all held in full, checked after the call
    for j in range(4):
        body.append(f"assert perm(loc(block_of({a}), offset_of({a}) + {j}).v_int) == write")
    body+=[f"assert perm(lvloc(block_of({a})).lv) == write"]
    body+=[f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).v_int)",
           f"exhale forall k: Int :: {{ loc(block_of({a}), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of({a}), k).d_int)",
           f"exhale acc(lvloc(block_of({a})).lv)","res := v_x__1","goto l_end","assert false","label l_end"]
    return method(name,"",[],[INT('res')],body)

def holder_method(call_n=3, name='f_holder'):
    # owns only [q+1, q+3), asks the callee for [q+1, q+1+call_n): the permission row of the call
    P,K,N='p_q__0','1','2'
    req=[INT('p_a__1'),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,'1','2','amt_0')+[f"(offset_of({P}) + 4) <= len(block_of({P}))"]
    ens=[INT('res')]+atom_clauses(P,'1','2','amt_0')
    body=["var t__5: Int","var t__6: Perm","var t__8: Int","var t__7: Int",f"t__5 := {call_n}","t__8 := 1",
          "assert "+conj(shape(P,'t__8','t__5')),
          f"assert perm(lvloc(block_of({P})).lv) > none",
          f"t__6 := perm(lvloc(block_of({P})).lv) / 2","assert none < t__6","assert t__6 < write"]
    rows=atom_perm(P,'t__8','t__5')
    body.append("assert "+rows[0]+"  // ROW")
    body.append("assert "+rows[1])
    body+= ["assert "+q for q in atom_rest(P,'t__8','t__5')]
    body+=[f"assert perm(lvloc(block_of({P})).lv) >= t__6","assert (0 <= 0) && (0 < t__5)",
           f"t__7 := f_get({P}, t__8, t__5, 0, t__6)","res := t__7","goto l_end","assert false","label l_end"]
    return method(name,"p_q__0: Ref, p_a__1: Int, amt_0: Perm",req,ens,body)

def wrap_method(ret_k='1', name='f_wrap'):
    P,N='p_p__0','p_n__1'
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,'1',N,'amt_0')+["0 < p_n__1"]
    ens=[INT('res')]+atom_clauses(P,ret_k,N,'amt_0')
    body=["var t__6: Perm","var t__7: Int","var t__8: Int","t__8 := 1",
          "assert "+conj(shape(P,'t__8',N)),
          "assert perm(lvloc(block_of(p_p__0)).lv) > none","t__6 := perm(lvloc(block_of(p_p__0)).lv) / 2","assert none < t__6","assert t__6 < write"]
    for q in atom_perm(P,'t__8',N): body.append("assert "+q)
    body+=["assert "+q for q in atom_rest(P,'t__8',N)]
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= t__6","assert (0 <= 0) && (0 < p_n__1)",
           f"t__7 := f_get({P}, t__8, {N}, 0, t__6)","res := t__7"]
    # return rows: the ensures atom's rows
    rr=atom_perm(P,ret_k,N)
    body.append("assert "+rr[0]+("  // ROW" if ret_k!='1' else ""))
    body.append("assert "+rr[1])
    body.append("assert "+conj(shape(P,ret_k,N)))
    body+=["assert "+q for q in atom_rest(P,ret_k,N)]
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0","goto l_end","assert false","label l_end"]
    return method(name,"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,body)

def loop_method(write='k+i', name='f_loop', extra=()):
    P,K,N='p_p__0','p_k__1','p_n__2'
    idx={'k+i':'(v_k__1 + v_i__3)','below':'(v_k__1 - 1)'}[write]
    req=[INT(K),INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,K,N,'amt_0')+list(extra)
    ens=[INT('res')]+atom_clauses(P,K,N,'amt_0')
    body=["var v_p__0: Ref","var v_k__1: Int","var v_n__2: Int","var v_i__3: Int","var kl_p_p__0__0: Perm","var t__0: Ref",
          "v_p__0 := p_p__0","v_k__1 := p_k__1","v_n__2 := p_n__2","v_i__3 := 0",
          "kl_p_p__0__0 := perm(lvloc(block_of(p_p__0)).lv)"]
    body+=[ "assert "+q for q in atom_perm(P,K,N)]
    body.append("label lh_0")
    body.append("while (((v_i__3 < v_n__2) ? 1 : 0) != 0)")
    inv=[INT('v_i__3'),"(p_p__0 != null) ==> acc(lvloc(block_of(p_p__0)).lv, kl_p_p__0__0)"]+atom_perm(P,K,N)
    inv.append(Q(P,K,N,f"loc(block_of({P}), k).d_int",extra=f"old[lh_0](loc(block_of({P}), k).d_int)"))
    inv.append(Q(P,K,N,f"((-2147483648 <= {cell(P)}.v_int) && ({cell(P)}.v_int <= 2147483647))".replace('-2147483648','(-2147483648)',1),extra=f"loc(block_of({P}), k).d_int"))
    inv.append("(0 <= v_i__3) && (v_i__3 <= v_n__2)")
    for x in inv: body.append("  invariant "+x)
    body.append("  decreases v_n__2 - v_i__3")
    body.append("{")
    L=f"loc(block_of(v_p__0), offset_of(v_p__0) + {idx})"
    body+=["  assert v_p__0 != null",
      "  assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
      f"  assert !(((offset_of(v_p__0) + {idx}) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + {idx})))",
      f"  t__0 := {L}",
      "  assert !((perm(t__0.v_int) != write) || (perm(t__0.d_int) != write))"+("  // ROW" if write=='below' else ""),
      "  t__0.v_int := 0","  t__0.d_int := true",
      "  v_i__3 := v_i__3 + 1",
      "  assert (p_p__0 != null) ==> (!(perm(lvloc(block_of(p_p__0)).lv) < kl_p_p__0__0))"]
    body+=["  assert "+q for q in atom_perm(P,K,N)]
    body.append("}")
    body+=["res := 0"]
    body+=rows_atom(P,K,N,'')
    body+=["assert perm(lvloc(block_of(p_p__0)).lv) >= amt_0","goto l_end","assert false","label l_end"]
    return method(name,"p_p__0: Ref, p_k__1: Int, p_n__2: Int, amt_0: Perm",req,ens,body)

def pair_method(body_kind, name='f_pair'):
    P,N='p_p__0','p_n__1'
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,'0',N,'amt_0')+[f"(offset_of({P}) + 1 + {N}) <= len(block_of({P}))"]
    ens=[INT('res')]+atom_clauses(P,'1',N,'amt_0')
    if body_kind=='trusted':
        return ["// the trusted shape: no body (a vlibc-style declaration)"]+method(name,"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,None) if False else None
    ens[6]+="  // ROW"
    return method(name,"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens,["res := 0","goto l_end","assert false","label l_end"])

def bodiless(name,formals,req,ens,ret='res: Int'):
    out=[f"method {name}({formals}) returns ({ret})"]
    out+=["  requires "+r for r in req]+["  ensures "+e for e in ens]+["  decreases"]
    return out

def pair_user(name='f_use_pair', read_after='p0'):
    # the caller holds [q, q+3) and the trusted callee takes [q, q+3) and says it gives [q+1, q+4)
    P='p_q__0'
    req=[INT('p_a__1'),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,'0','3','amt_0')+[f"(offset_of({P}) + 4) <= len(block_of({P}))"]
    ens=[INT('res')]
    body=["var t__6: Perm","var t__7: Int","var t__8: Int","t__8 := 3",
          "assert "+conj(shape(P,'0','t__8')),
          f"assert perm(lvloc(block_of({P})).lv) > none",f"t__6 := perm(lvloc(block_of({P})).lv) / 2","assert none < t__6","assert t__6 < write"]
    body+=["assert "+q for q in atom_perm(P,'0','t__8')]
    body+=["assert "+q for q in atom_rest(P,'0','t__8')]
    body+=["assert perm(lvloc(block_of(p_q__0)).lv) >= t__6",
           "t__7 := f_pair(p_q__0, t__8, t__6)"]
    if read_after=='p0':
        body.append("assert perm(loc(block_of(p_q__0), offset_of(p_q__0) + 0).v_int) > none  // ROW")
    else:
        body.append("assert perm(loc(block_of(p_q__0), offset_of(p_q__0) + 3).v_int) > none  // ROW")
    body+=["res := 0","goto l_end","assert false","label l_end"]
    return method(name,"p_q__0: Ref, p_a__1: Int, amt_0: Perm",req,ens,body)

def pair_trusted(ens_k='1'):
    P,N='p_p__0','p_n__1'
    req=[INT(N),"(none < amt_0) && (amt_0 < write)",WFP(P)]+atom_clauses(P,'0',N,'amt_0')+[f"(offset_of({P}) + 1 + {N}) <= len(block_of({P}))"]
    ens=[INT('res')]+atom_clauses(P,ens_k,N,'amt_0')
    return bodiless('f_pair',"p_p__0: Ref, p_n__1: Int, amt_0: Perm",req,ens)

HEAD=lambda s:[s]
if __name__=='__main__':
    C=["S52 (a): a range atom with the bounds offset_of(p) + k (record 0065 item 8)."]
    write_fixture(OUT+'s52_a_offset_range.vpr',['verified'],C+[
      "callee f_get (owns_range(p + k, n), a read p[k + i], return rows), caller f_caller (a derived base &a[1] bound to a Ref local, k = 1, n = 2), f_wrap (a constant k = 1: the call and the return), f_loop (a loop writing p[k + i]), f_get__wf (the framing interval)"],
      [get_method(),caller_method(),wrap_method(),loop_method(),get_wf('(p_k__1 + p_i__3)',mark=False)])
    def tw(name,expects,comment,ms): write_fixture(OUT+name,expects,["S52 (a) twin: "+comment],ms)
    tw('s52_a_callee_read_below_fail.vpr',[('assert:assertion.false',0)],"the callee reads p[k - 1], one slot below the atom's range: the permission row fails (one error)",[get_method('below',mark_perm=True,extra=('1 <= p_k__1',))])
    tw('s52_a_callee_read_past_fail.vpr',[('assert:assertion.false',0)],"the callee reads p[k + n], the first slot past the atom's range: the permission row fails",[get_method('past',mark_perm=True,extra=('(offset_of(p_p__0) + p_k__1) + p_n__2 < len(block_of(p_p__0))',))])
    tw('s52_a_wf_read_zero_fail.vpr',[('assert:assertion.false',0)],"f__wf: the ensures reads p[0] under owns_range(p + k, n) with 0 <= k: the framing interval [off + k, off + k + n) does not contain slot off + 0 for k > 0 (k may be 1)",[get_wf('0')])
    tw('s52_a_caller_shape_fail.vpr',[('assert:assertion.false',0)],"the caller passes &a[1] with k = 1, n = 3: the range ends at slot 5 of a 4-slot block: the shape row of the call fails",[get_method(),caller_method(n_arg=3,mark='shape')])
    tw('s52_a_caller_holds_less_fail.vpr',[('assert:insufficient.permission',0)],"the caller owns [q + 1, q + 3) and asks f_get for [q + 1, q + 4): the shape holds, the first acc row of the call fails",[get_method(),holder_method()])
    tw('s52_a_return_offset_fail.vpr',[('assert:insufficient.permission',0)],"f_wrap owns [p + 1, p + 1 + n) and its ensures says owns_range(p, n): the return row for slot off + 0 fails",[get_method(),wrap_method(ret_k='0')])
    tw('s52_a_loop_below_fail.vpr',[('assert:assertion.false',0)],"the loop writes p[k - 1] (below the range place): the write's permission row fails at its first iteration",[loop_method('below',extra=('1 <= p_k__1',))])
    tw('s52_a_callee_read_below_noroom_fail.vpr',[('assert:assertion.false',0),('assert:assertion.false',1)],"the callee reads p[k - 1] WITHOUT the hypothesis 1 <= k: TWO errors, the bound row (`!((off + (k - 1)) < 0 || ...)`: k may be 0) and the permission row (slot off + k - 1 is below the atom): a C-level must-fail test of a read just below an offset range registers both lines or states the room",[get_method('below',mark_perm='both')])
    # the partner hazard
    tw('s52_a_partner_caller_fail.vpr',[('assert:assertion.false',0)],"the partner hazard: requires owns_range(p, n) beside ensures owns_range(p + 1, n) written as if matched; f_pair is a trusted declaration (no body), the caller holds [q, q + 3), the call takes [q, q + 3) and gives [q + 1, q + 4); the caller's read of q[0] after the call fails (slot q + 0 was taken and not given back)",[pair_trusted(),pair_user()])
    write_fixture(OUT+'s52_a_partner_matched_mutant.vpr',['verified'],["S52 (a) MUTANT (what a lowering that matched the partners by the parameter alone would write): the contract says requires owns_range(p, n) and ensures owns_range(p + 1, n), the ensures is written with the requires' offset (as if matched); the caller reads q[0] after the call and Silicon accepts it (the C contract does not return slot q + 0): the false accept the refusal of item 8 prevents. Not a test of the tool."],[pair_trusted('0'),pair_user()])
    tw('s52_a_partner_body_fail.vpr',[('postcondition:insufficient.permission',0)],"the same pair WITH a body that returns at once: Silicon's own check of the ensures fails (the method holds [p, p + n), the ensures asks [p + 1, p + n + 1))",[pair_method('body')])

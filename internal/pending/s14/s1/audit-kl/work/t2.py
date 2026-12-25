# hand-made mutants: each (name, file, edit) accepted or refused; an accepted one is printed with ACCEPTED
import h, mut, re, sys
L=h.load(sys.argv[1] if len(sys.argv)>1 else "snap"); T=h.A/"snap/scripts/testdata/part_k"; K=h.S/"lint-owner-b/kfinal"
def P(n): return (T/f"{n}.vpr") if (T/f"{n}.vpr").exists() else K/f"{n}.vpr"
cache={}
def base(n):
    if n not in cache: cache[n]=mut.F(P(n))
    return cache[n]
def idx(rows, pat, k=0):
    m=[i for i,(t,_) in enumerate(rows) if re.search(pat,t)]
    return m[k]
def show(name, rows, f):
    r=mut.run(L, rows, f.head)
    print(("ACCEPTED " if not r else "refused  ")+name+("" if not r else "  <- "+re.sub(r"^m:","",r[0])[:140]))
    sys.stdout.flush(); return r
def sub(n, name, pat, repl, k=None, extra=None):
    """replace in the k-th matching line (None: all)"""
    f=base(n); rows=list(f.rows); hit=0
    for i,(t,e) in enumerate(rows):
        if re.search(pat,t):
            if k is None or hit==k: rows[i]=(re.sub(pat,repl,t),e)
            hit+=1
    if not hit: print("NO HIT", name); return
    return show(f"{n}: {name}", rows, f)
def ins(n, name, pat, new, after=True, k=0):
    f=base(n); i=idx(f.rows,pat,k); rows=list(f.rows); j=i+1 if after else i
    rows[j:j]=[(x,[]) if isinstance(x,str) else x for x in new]; return show(f"{n}: {name}", rows, f)
def main():
    a="a1_last"
    # swaps, wrappers
    sub(a,"wand sides swapped everywhere",r"acc\(PW_node__0\((\w+)\), write\) --\* acc\(PW_node__0\((\w+)\), write\)",r"acc(PW_node__0(\2), write) --* acc(PW_node__0(\1), write)")
    sub(a,"entry package: right side is the cursor",r"^(  package acc\(PW_node__0\(v_n__0\), write\) --\* acc\(PW_node__0\()w_h_0",r"\1v_n__0")
    sub(a,"wrapper without liveness",r"^  acc\(PL_node__0\(x\), write\) && .*",r"  acc(PL_node__0(x), write)")
    sub(a,"wrapper with true",r"^  acc\(PL_node__0\(x\), write\) && .*",r"  true")
    sub(a,"wrapper half amount",r"^  acc\(PL_node__0\(x\), write\) && ",r"  acc(PL_node__0(x), 1/2) && ")
    sub(a,"link row: no null test",r"assert \(w_p_0 != null\) && \((v_n__0 == .*)\)$",r"assert (\1)")
    sub(a,"link row: implication",r"assert \(w_p_0 != null\) && \((v_n__0 == .*)\)$",r"assert (w_p_0 != null) ==> (\1)")
    sub(a,"link row: or true",r"assert \(w_p_0 != null\) && \((v_n__0 == .*)\)$",r"assert (w_p_0 != null) && ((\1) || true)")
    sub(a,"link row: or null cursor",r"assert \(w_p_0 != null\) && \((v_n__0 == .*)\)$",r"assert (w_p_0 != null) && ((\1) || (v_n__0 == null))")
    sub(a,"script without unfold (dropped line replaced by blank)",r"^\s+unfold acc\(PW_node__0\(v_n__0\), write\)$","")
    sub(a,"step guard ==",r"if \(v_n__0 != w_p_0\) \{","if (v_n__0 == w_p_0) {")
    sub(a,"step guard && true",r"if \(v_n__0 != w_p_0\) \{","if ((v_n__0 != w_p_0) && (v_n__0 != null)) {")
    # hidden statements
    for st in ("inhale false","assume false","f_nodes_last__1(v_n__0)","v_n__0 := null","exhale acc(PL_node__0(v_n__0), write)","quasihavoc acc(PL_node__0(v_n__0), write)","t__0 := new()","label xx","goto l_end","var qq: Ref","refute true","constraining (t__0) { }","fresh t__0"):
        sub(a,f"statement behind a row before the link row: {st}",r"^(      assert \(w_p_0 != null\) ==> \(offset_of\(w_p_0\) == 0\))$",rf"\1 {st}")
        sub(a,f"statement behind a give-back row: {st}",r"^(      assert \(w_c_0 != null\) ==> \(offset_of\(w_c_0\) == 0\))$",rf"\1 {st}")
        sub(a,f"statement behind an ordinary row: {st}",r"^(      assert \(v_n__0 != null\) ==> \(offset_of\(v_n__0\) == 0\))$",rf"\1 {st}")
        ins(a,f"row + statement between the entry package and the while: {st}",r"^  package ",[f"  assert true {st}"])
    # invariants
    f=base(a)
    wi=r"^    invariant acc\(PW_node__0\(v_n__0\), write\) --\*"
    line=f.rows[idx(f.rows,wi)][0]
    ins(a,"second wand invariant, same",wi,[f.rows[idx(f.rows,wi)]])
    ins(a,"second wand invariant, W(v, v)",wi,[line.replace("w_h_0","v_n__0")])
    ins(a,"wand in a requires",r"^  requires acc\(PL_node__0\(p_n__0\)",["  requires acc(PW_node__0(p_n__0), write)"])
    ins(a,"wrapper in the measure",r"^    decreases PL_node",["    decreases PW_node__0(v_n__0)"])
    ins(a,"invariant false behind the wand",wi,["    invariant false"])
    ins(a,"invariant perm(PL(v)) >= write behind the wand",wi,["    invariant perm(PL_node__0(v_n__0)) >= write"])
    ins(a,"invariant w_p_0 fact behind the wand",wi,["    invariant v_n__0 != null"])
    # ghosts
    ins(a,"w_h_0 := v in the body",r"^    w_p_0 := v_n__0",["    w_h_0 := v_n__0"])
    ins(a,"w_p_0 := v before the step",r"^    if \(v_n__0 != w_p_0\)",["    w_p_0 := v_n__0"],after=False)
    ins(a,"cursor := t__0 between the step's } and the leak rows",r"^    assert forperm t: Ref \[t.tok\] :: false",["    v_n__0 := t__0"],after=False)
    ins(a,"cursor := null after the leak rows",r"^    assert forperm x: Ref \[PW_node__0\(x\)\] :: false",["    v_n__0 := null"])
    ins(a,"cursor := null right after w_c := v",r"^  w_c_0 := v_n__0",["  v_n__0 := null"])
    ins(a,"cursor := t between w_h := v and package",r"^  w_h_0 := v_n__0",["  v_n__0 := null"])
    ins(a,"exhale of the wrapper",r"^  w_c_0 := v_n__0",["  exhale acc(PW_node__0(w_c_0), write)"])
    ins(a,"exhale of the unit (not the walk's)",r"^  w_c_0 := v_n__0",["  exhale acc(PL_node__0(v_n__0), write)"])
    ins(a,"unfold PW outside",r"^  w_c_0 := v_n__0",["  unfold acc(PW_node__0(w_c_0), write)"])
    ins(a,"apply outside",r"^  w_c_0 := v_n__0",["  apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)"])
if __name__=="__main__": main()

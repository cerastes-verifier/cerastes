exec(open("build/e2s2-lintref/tools/mut5r.py").read())
m=find(r"^method f_fill_nonneg__1\(")
def nth(pat,k=0):
    return [i for i,l in enumerate(lines,1) if i>m and re.search(pat,l)][k]
l=nth(r"^  ensures forall k: Int :: .*acc\(loc\(block_of\(p_a__0\), k\)\.v_int")
run("TRUSTED ensures acc row: hi count n -> n+n (grants MORE than the requires gave)",l,lambda s:s.replace("(offset_of(p_a__0) + p_n__1)","(offset_of(p_a__0) + (p_n__1 + p_n__1))"))
run("TRUSTED ensures acc row: hi count n -> n+1 (the same hole, one cell)",l,lambda s:s.replace("(offset_of(p_a__0) + p_n__1)","(offset_of(p_a__0) + (p_n__1 + 1))"))
run("TRUSTED ensures acc row: lo `offset_of(p)` kept, hi uses ANOTHER formal's count (p_n -> amt-free literal 100)",l,lambda s:s.replace("(offset_of(p_a__0) + p_n__1)","(offset_of(p_a__0) + 100)"))

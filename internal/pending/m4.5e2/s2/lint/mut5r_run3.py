exec(open("build/e2s2-lintref/tools/mut5r.py").read())
if "forall_max" in sys.argv[2]:
    for ln,lab in ((79,"loop inv acc row"),(80,"loop inv flag-acc row"),(81,"loop inv flags row"),(82,"loop inv range row"),(83,"loop inv values row")):
        run(lab+": lo offset -> 0",ln,lambda s:s.replace("(offset_of(p_a__0) <= k)","(0 <= k)"))
        run(lab+": hi count n -> 1",ln,lambda s:s.replace("(offset_of(p_a__0) + p_n__1)","(offset_of(p_a__0) + 1)"))
    run("loop invariant: ALL of row 79's bound replaced by [0,0)",79,lambda s:s.replace("((offset_of(p_a__0) <= k) && (k < (offset_of(p_a__0) + p_n__1)))","((0 <= k) && (k < 0))"))
    run("callee-exit return flag row hi -> 1 (L114)",114,lambda s:s.replace("(offset_of(p_a__0) + p_n__1)","(offset_of(p_a__0) + 1)"))
    s=lines[112]
    run("shape assert (L113): `0 <= p_n` conjunct dropped",113,lambda s:s.replace(" && (0 <= p_n__1))"," && true)",1) if " && (0 <= p_n__1))" in s else s.replace("(0 <= p_n__1)","true",1))
    run("shape assert (L113): len bound `<=` -> `<`",113,lambda s:s.replace("<= len(block_of(p_a__0))))","< len(block_of(p_a__0))))") if "<= len(block_of(p_a__0))))" in s[-60:] else s)
else:
    l=find(r"^  assert \(\(\(t__5 != null\)")
    run("call shape assert: `0 <= t__6` -> true",l,lambda s:s.replace("(0 <= t__6)","true"))
    run("call shape assert: bound `<= len` -> `< len`",l,lambda s:s.replace("<= len(block_of(t__5))","< len(block_of(t__5))"))
    run("call shape assert: offset dropped from the bound",l,lambda s:s.replace("((offset_of(t__5) + t__6) <= len","(t__6 <= len"))
    run("call shape assert: dropped",l,drop)

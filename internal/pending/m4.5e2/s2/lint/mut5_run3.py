exec(open("build/e2s2-lintref/tools/mut5.py").read().replace("E=sys.argv  # placeholder", ""))
F1="s52_e_forall_offset.vpr"; F2="s52_e_two_classes.vpr"
for F,c in ((F1,"1"),(F2,"0")):
    ls=(d/F).read_text().splitlines()
    wf=[i for i,l in enumerate(ls,1) if re.search(r"^  assert .*==> \(forall q0: Int :: \{ hvq_",l)]
    print(F,"wf rows",wf)
    l=wf[0]
    run(F,"__wf row: class read offset - c -> - c+1 (every occurrence)",l,lambda s:s.replace(f"- offset_of(p_p__0) - {c})",f"- offset_of(p_p__0) - {int(c)+1})"))
    run(F,"__wf row: class offset dropped (q0 - offset_of(p))",l,lambda s:s.replace(f"(q0 - offset_of(p_p__0) - {c})","(q0 - offset_of(p_p__0))"))
    run(F,"__wf row: bound `p_n - 1` -> `p_n` in the upper bound",l,lambda s:s.replace("< (p_n__1 - 1)","< p_n__1"))

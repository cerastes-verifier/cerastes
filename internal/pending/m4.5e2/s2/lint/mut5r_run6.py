exec(open("build/e2s2-lintref/tools/mut5r.py").read())
if "forall_copy_loop" in sys.argv[2]:
    for ln in (71,151):
        TIE="(q1 == (offset_of(p_src__1) + (q0 - offset_of(p_dst__0))))"
        if ln==151: continue
    l=71
    run("REAL two-class ensures: tie -> true",l,lambda s:s.replace("(q1 == (offset_of(p_src__1) + (q0 - offset_of(p_dst__0))))","true"))
    run("REAL two-class ensures: tie base offset_of(src) -> offset_of(dst)",l,lambda s:s.replace("(offset_of(p_src__1) + (q0","(offset_of(p_dst__0) + (q0"))
    run("REAL two-class ensures: tie `q0 - offset_of(dst)` -> `q0 - offset_of(dst) - 1`",l,lambda s:s.replace("(q0 - offset_of(p_dst__0))))","(q0 - offset_of(p_dst__0) - 1)))",1))
    run("REAL two-class ensures: class-0 read `q0 - offset_of(dst)` -> `q0` (all)",l,lambda s:s.replace("(q0 - offset_of(p_dst__0))","q0"))
    l2=[i for i,x in enumerate(lines,1) if i>100 and x.lstrip().startswith("assert forall q0: Int, q1")][0]
    run("REAL two-class assert (call/loop row): tie -> true",l2,lambda s:re.sub(r"\(q1 == \([^()]*\([^()]*\)\)\)","true",s,1))
else:
    # S52 e fixtures through the wf rows
    pass

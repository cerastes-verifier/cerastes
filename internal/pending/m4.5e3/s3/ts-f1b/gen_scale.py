#!/usr/bin/env python3
"""scaling probe (time only): a failing loop and a failing check over a clause that bounds k members.  Usage: gen_scale.py <prelude.vpr> <outdir>"""
import sys, os
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_s3.py")).read().split("fill_family(); past_family()")[0])


def reqs(st, p, hi):
    D = D_range("p_p", "p_n")
    out = []
    for j, kind in st.leaves[1:]:
        out.append(qf("p_p", "p_n", [(j, kind)], f"{rd('p_p', 'q0', j, kind, D(elem('p_p', 'q0')))} >= 0"))
    return out


def body_of(leaves, read):
    terms = [cm(read(j, kind) + " >= 0") for j, kind in leaves]
    out = terms[0]
    for t in terms[1:]:
        out = cm(f"{out} && {t}")
    return out


for k in (4, 8):
    st = S([(0, "int")] + [(j, "long") for j in range(1, k)])
    D = D_range("p_p", "p_n")
    frames, flags = [], []
    for j, kind in st.leaves:
        fr, _, fl = rows("v_p", "v_i", j, kind, D, S_=S0)
        frames.append(fr)
        flags.append(fl)
    E = elem("v_p", "q0")
    cl = qf("v_p", "v_i", st.leaves, body_of(st.leaves, lambda j, kind: rd("v_p", "q0", j, kind, D(E))))
    for suf, val, exp in (("", "1", "verified"), ("_fail", "(-1)", "errors 1")):
        range_loop(f"z_loop{k}{suf}", exp, f"scaling: a loop over a range, {k} members bounded in one clause", st, [(0, "int", val)], (), frames,
                   flags, cl, requires=reqs(st, "p_p", "p_n"))
    x = "v_v"
    st2 = S([(j, "int") for j in range(k)])
    w = [(i, j, "int", str(i)) for i in range(3) for j in range(k)]
    rr = []
    for j in range(k):
        rr += check_rows(x, "3", j, "int")
    line = check_line(x, "3", st2.leaves, body_of(st2.leaves, lambda j, kind: direct(x, j, kind)))
    check_method(f"z_check{k}", "verified", f"scaling: a check over a local array, {k} members bounded", st2, w, rr, line)
    check_method(f"z_check{k}_fail", "errors 1", f"twin: the last member of v[1] is -1", st2,
                 [(1, k - 1, "int", "(-1)") if (t[0], t[1]) == (1, k - 1) else t for t in w], rr, line)
    check_method(f"z_check{k}_unwritten_fail", "errors 1", f"twin: the last member of v[1] unwritten", st2,
                 [t for t in w if (t[0], t[1]) != (1, k - 1)], rr, line)

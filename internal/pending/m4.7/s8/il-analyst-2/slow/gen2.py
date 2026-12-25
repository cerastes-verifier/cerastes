#!/usr/bin/env python3
"""Hand-edited variants of emitted programs, for TIMING ONLY (they prove nothing). usage: gen2.py in.vpr variant out.vpr"""
import sys, re
src, variant, out = sys.argv[1:4]
t = open(src).read().split("\n")
def method_range(name):
    i = next(k for k, l in enumerate(t) if l.startswith("method " + name + "("))
    j = next(k for k in range(i, len(t)) if t[k] == "}")
    return i, j
main = next(l for l in t if re.match(r"method (f_main__\d+|f_many__\d+)\(", l)).split()[1].split("(")[0]
i, j = method_range(main)
head, body, tail = t[:i], t[i:j + 1], t[j + 1:]
CALL = re.compile(r"(\s*(?:\w+ := )?\w+\(.*, )perm\((lvloc\(.*\)\.lv)\) / 2\)$")
def drop(pred):
    return [l for l in body if not pred(l)]
if variant == "amt_assign":
    # the lent amount bound to a Perm local by an assignment (what the lowering's bind() writes)
    new, k = [], 0
    for l in body:
        m = CALL.match(l)
        if m:
            k += 1
            ind = l[:len(l) - len(l.lstrip())]
            new.append("%svar a%d: Perm" % (ind, k))
            new.append("%sa%d := perm(%s) / 2" % (ind, k, m.group(2)))
            new.append("%sa%d)" % (m.group(1), k))
        else:
            new.append(l)
    body = new
elif variant == "amt_const":
    # the lent amount written as a constant 1/2 (the chunk stays 1/1 between calls)
    body = [CALL.sub(r"\g<1>1/2)", l) for l in body]
elif variant == "amt_var":
    # the lent amount: a havocked local bound by one inhale per call, equal to half the held amount
    new, k = [], 0
    for l in body:
        m = CALL.match(l)
        if m:
            k += 1
            x = m.group(2)
            ind = l[:len(l) - len(l.lstrip())]
            new.append("%svar a%d: Perm" % (ind, k))
            new.append("%sinhale a%d == perm(%s) / 2" % (ind, k, x))
            new.append("%sa%d)" % (m.group(1), k))
        else:
            new.append(l)
    body = new
elif variant == "amt_rows":
    # the four rows about the amount removed (call statement unchanged)
    body = drop(lambda l: l.strip().startswith(("assert none < (perm(lvloc", "assert (perm(lvloc(block_of", "assert perm(lvloc(block_of(v_head__0)).lv) >", "assert perm(lvloc(block_of(v_n__0)).lv) >")))
elif variant == "sep":
    body = drop(lambda l: re.search(r"\) ==> \(lvloc\(block_of\(.*\) != lvloc\(block_of\(", l) is not None)
elif variant == "held":
    body = drop(lambda l: re.match(r"\s*assert .*(perm\(P_nodes__1|\.lv\) == write\)$|\.lv\) > none\)$)", l) is not None)
elif variant == "cell":
    body = drop(lambda l: re.match(r"\s*assert (v_head__0 != null$|\(v_head__0 == null\)|offset_of\(v_head__0\)|perm\(v_head__0\.|v_head__0\.d_ptr|\(\(v_head__0\.v_ptr)", l) is not None)
elif variant == "measure":
    body = drop(lambda l: re.search(r"assert \(\(.*\) \? pg_nodes_count__0\(.*\) : 0\) < 2147483647", l) is not None)
elif variant == "noif":
    body = drop(lambda l: re.match(r"\s*if \(t__\d+ == v_head__\d+\) \{ \}$", l) is not None)
elif variant == "leak":
    body = drop(lambda l: "assert forperm" in l)
else:
    sys.exit("unknown variant")
open(out, "w").write("\n".join(head + body + tail))

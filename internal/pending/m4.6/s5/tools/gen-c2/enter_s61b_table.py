#!/usr/bin/env python3
"""Enter S61 (b)'s fixtures as tests/viper-smoke/memory/s61_b_*.vpr the way session 3 entered (a) and (c): the encoder's own
Viper of the matching C test, regenerated with scripts/regen_vpr.py (c23), under a header.

    python3 enter_s61b_table.py <regen dir> <frozen name>          # writes the files (refuses to overwrite)

The expect line of an error file is `error assert:assertion.false @ L?` until a first run gives the Viper line (and the
Viper reason: `precondition:...`/`postcondition:...` where the failing row is a call or a return): correct it then, with the
reason in the header (question 160)."""
import sys, os, re
W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/"
D = os.path.dirname(os.path.abspath(__file__)) + "/"
regen, frozen = sys.argv[1], sys.argv[2]
for line in open(D + "s61b_table_map.tsv"):
    name, test, kind = line.rstrip("\n").split("\t")
    src = open(W + "internal/pending/m4.6/s1/s61/fixtures/%s.vpr" % name).read().split("\n")
    desc = [l for l in src[:3] if l.startswith("// S61")][0]
    desc = re.sub(r"^// ", "", desc)
    vpr = open(os.path.join(regen, test + ".c23.vpr")).read()
    exp = "// expect: verified" if kind == "verified" else "// expect: error assert:assertion.false @ L?"
    head = [exp,
            "// " + desc.rstrip(".") + ". The encoder's own Viper of %s (%s, c23), regenerated with scripts/regen_vpr.py." % (test, frozen),
            "// Part C2 (M4.6, record 0075 item 11): the fixture the hand-emitted S61 (b) program stood for; the read-only block GB_T__0 at write / 2, its eight value rows and the holders' groups are the encoder's."]
    out = W + "tests/viper-smoke/memory/%s.vpr" % name
    if os.path.exists(out):
        sys.exit("refusing to overwrite " + out)
    open(out, "w").write("\n".join(head) + "\n" + vpr)
    print("wrote", out)

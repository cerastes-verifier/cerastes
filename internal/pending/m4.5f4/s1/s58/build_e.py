#!/usr/bin/env python3
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen58 as G
from gen58 import finalize, after
def build():
    for k, what in (("loop_entry", "an unheld parameter p at a loop's entry row (the loop over p; two instances a and b held)"), ("call_held", "an unheld parameter p at a call's held row (nodes_dispose(p); two instances held)"),
                    ("fold_nested", "an unheld pointer as the nested instance of a written fold (m->next = p; two instances held)"), ("ternary", "n = c ? a : b before a loop over n (two instances held; a hand-written exemption of a and b at the back edge)")):
        A = "assert:assertion.false"
        tok = "assert (v_p__3 != null) ==> (!((perm(loc(block_of(v_p__3), (-1)).tok) != write)"
        spec = {"loop_entry": [(A, after("method f_e__20", tok), 1)], "call_held": [(A, after("method f_e__20", tok), 1)],
                "fold_nested": [(A, after("method f_e__20", "assert (v_m__6 != null) ==> (perm(PL_node__0("), 1)], "ternary": []}[k]
        finalize(f"s58_e_{k}.vpr", spec, f"S58 (e)(i) {what}. Expected under --exhaleMode=2 (the harness's silicon_command adds it for a file that declares a predicate; Part T): " + ("verified" if k == "ternary" else "the user's permission error alone") + ". Under greedy Silicon the same file also draws an internal error (the two-chunk limit)", G.parts_e(k))
if __name__ == "__main__":
    build()

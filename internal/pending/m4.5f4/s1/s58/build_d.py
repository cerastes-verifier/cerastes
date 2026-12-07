#!/usr/bin/env python3
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen58 as G
from gen58 import finalize

def build():
    for guard in ("cell", "plain"):
        G.GUARD = guard
        sfx = "" if guard == "cell" else "_plain"
        finalize(f"s58_d_alias{sfx}.vpr", [], f"S58 (d) the inserted unfold through a pointer of unknown alias (q = c ? a : b over two held list instances, then `if (q != NULL) q->value`), {guard} guard. Expected: verified under --exhaleMode=2 (the harness's silicon_command adds it for a file that declares a predicate; plain greedy mode: unfold.failed, internal, exit 3)",
                 [G.predicate_list(), G.alias_fn(), G.B.prelude(), G.wf_alias()])
        finalize(f"s58_d_stack{sfx}.vpr", [], f"S58 (d) (a)'s consumer with the {guard} guard on every inserted unfold", G.parts_a())
        finalize(f"s58_d_dispose{sfx}.vpr", [], f"S58 (d) (m)'s dispose loop with the {guard} guard", G.parts_m("base"))
    G.GUARD = "cell"
if __name__ == "__main__":
    build()


def build_probe():
    G.PROBE = True
    for guard in ("cell", "plain"):
        G.GUARD = guard
        sfx = "" if guard == "cell" else "_plain"
        finalize(f"s58_d_probe_stack{sfx}.vpr", [], f"S58 (d) probe: (a) with every repeated inserted unfold (the second and third dereferences in stack_pop, the one before free(n) in the loops) replaced by `assert false` under the {guard} guard: it verifies exactly when the repeated unfold's guard is false on every path (no second path)", G.parts_a())
    G.PROBE = False
    G.GUARD = "cell"


def build_probe_alias():
    G.PROBE = True
    for guard in ("cell", "plain"):
        G.GUARD = guard
        sfx = "" if guard == "cell" else "_plain"
        finalize(f"s58_d_probe_alias{sfx}.vpr", [], f"S58 (d) probe: the unknown-alias function (q = c ? a : b) with a second dereference of q whose inserted unfold is `assert false`, {guard} guard: verifies (under --exhaleMode=2) exactly when the second unfold's guard is false on every path", [G.predicate_list(), G.alias_fn(True), G.B.prelude(), G.wf_alias()])
    G.PROBE = False
    G.GUARD = "cell"


def build_probe_alias_open():
    G.PROBE = True
    for guard in ("cell", "plain"):
        G.GUARD = guard
        sfx = "" if guard == "cell" else "_plain"
        finalize(f"s58_d_probe_alias_open{sfx}.vpr", [], f"S58 (d) probe: a node opened by an inserted unfold while another instance of unknown alias is held (a, b); the repeated dereference's unfold is `assert false`, {guard} guard: verifies exactly when its guard is false on every path", [G.predicate_list(), G.alias_open_fn(), G.B.prelude(), G.wf_alias_open()])
    G.PROBE = False
    G.GUARD = "cell"

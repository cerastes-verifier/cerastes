"""rec_atl.py: record 0076 after Audits A and T and Part L's code: items 12, 20, 21, 22, 'Not built' (documents only)."""
import os
from pathlib import Path
W = Path(os.environ.get('PGROOT', '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7')); p = W / 'internal/decisions/0076-function-pointers.md'; s = p.read_text()
def rep(o, n):
    global s
    assert s.count(o) == 1, (s.count(o), o[:90]); s = s.replace(o, n)
# Part T
rep("(not a function type's: \"Not built\", as `K **`)", "(a function type's too since item 21)")
rep("(A function typedef declared twice so is an error: item 12.)", "(A function typedef declared twice with different contracts is an error: item 12. With equal contracts, or none, and parameters that differ only in the function type of a table's elements, the first spelling is kept silently in the same way, with the same limit: Audit T.)")
rep("and a second instance beside one over a place, stay refused (\"Not built\", item 13).", "and a second instance beside one over a place, stayed refused in session 5; the owner then had both built (items 21 and 22).")
rep("or whose parameter is a `K **` (a table: refused since Part A, kept at Part R; about ten lines and a check, M8)", "`K ***` among its parameters")
# Part A
rep("The call's rows then see a constant or a plain local, so `check.cpp`'s rule and the lowering are unchanged: the emitted Viper is that of the program that writes the local itself.",
"The call's rows then see a constant or a plain local, so `check.cpp`'s rule and the lowering are unchanged: the emitted Viper is that of the program that writes the local itself, with one difference (Audit A): in the world of `owning` links (records 0071 and 0073) the unfolds that the reader inserts for the statement stand before the reads, so a read through another name of a node that the call unfolds is accepted, where the program with the local written by hand is told `permission`. Nothing between the unfold and the call has an effect.\n"
"    - Outside a declaration statement the locals and the call stand in a block of their own, so that a later `case` label or a `goto` past the statement jumps over no declaration.\n"
"    - A function pointer is such a pointer (`f(l, w->cb)`): its function type is compared as a declaration compares it, and the read is no conversion site.\n"
"    - A default argument of C++ that is not a plain constant is refused (its error would stand at the callee's declaration; M8).")
# Part L
rep("    - *Three or more instances* in one clause list keep the strict rows, and beside a place they are refused (M8).",
"    - *The two lists name the same places* (item 13's rule for two): where one of the `requires` and the `ensures` holds instances over places, the other holds instances of the same predicate over the same set of places, or no instance; a list without an instance may hold one lone `cerastes_owns(*n)` of one of those places (question 802). A function that gives up two lists keeps both instances and says that both are empty (`*a == NULL && *b == NULL`); `ensures(owns(*a) && owns(*b))` is refused (no consumer; M8).\n"
"    - *A getter* beside places is applied to `*n`, or to a bare parameter over which the same list (for `cerastes_old_value` and the measure the `requires`) holds an instance of its predicate.\n"
"    - *Three or more instances* in one clause list keep the strict rows, and beside a place they are refused (M8).")
rep("a second instance beside one over a place (question 801);", "a third instance, or one of another predicate, beside one over a place; a list that gives up two places at once (item 22);")
p.write_text(s); print('record 0076 edited')

q = W / 'internal/decisions/0016-ci.md'; t = q.read_text(); o = "The pool forks its workers; where `fork` is missing the lint runs in one process."; assert t.count(o) == 1
q.write_text(t.replace(o, "The pool forks its workers; where `fork` is missing, more than one process is an error (one process, `--jobs 1`, needs no pool).")); print('record 0016 edited')

"""Record 0076 item 17 before Part N2's code (S62 (e), session 5)."""
import sys
p = sys.argv[1]; s = open(p).read()
i = s.index("17. **The address of a local** (Part N2;"); j = s.index("**Diagnostics", i) if "**Diagnostics" in s[i:] else s.index("\n## ", i)
print(s[i:j])
new = '''17. **The address of a local** (Part N2; answer 716; S62 (e) of session 5: the rows are item 16's, over the local's cell, with none of their own). The argument of item 15 may also be `&x`, `x` a pointer local of
    the caller (no parameter, no `static`, no marker, not `owning`). `x` is then a memory cell (record 0032), and the instance, `fold`, `unfold`, an argument by value (`nodes_dispose(x)`) and the caller's reads take
    `x` as the value its cell holds at that point, read anew at each statement (one copy per statement, never one per variable); its address is taken only as such an argument (a check over the whole body; `check.cpp` repeats it). A call that returns an instance may
    give `x` its value (`x = create();`, and as its initializer), read as the call into a temporary and a store. Refused: a loop that carries an instance or folds one in a function with such a local (0070 item 11: so no list is built by `push(&x, i)` in a loop yet), a getter, `cerastes_unfolding` or a
    lemma over `x` (copy it into a plain local first), `&p` of a parameter, `&x->next`, `&x` for a function without an instance over that place, an `owning` list variable and every other use of `&x`.

'''
s = s[:i] + new + s[j:]
a = "| (e) the address of a local | before Part N2 | |"
assert s.count(a) == 1
s = s.replace(a, "| (e) the address of a local (session 5; `internal/pending/m4.7/s5/il-analyst-g-report-1.md`; the caller spliced from cerastes's own emission) | the positives (fold, push twice, filter, unfold, a read, dispose by reference and by value, a null head, two locals) verify in 7 to 23 s; `assert false` fails at each of 11 points; stale copies, a lost or overwritten list, an uninitialized local, two aliased locals, a missing `fold` or `unfold` and a pointer kept past the block fail at their rows; no new row, no lint rule | item 17 as written, with its list of what stays refused |")
open(p, 'w').write(s)

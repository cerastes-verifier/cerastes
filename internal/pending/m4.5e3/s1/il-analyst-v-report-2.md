# il-analyst-V, report 2 (session 1, Part K, the checker's side). Files: src/vir/vir.h, vir.cpp, check.cpp. No counsel call.

## K1: vir::bound_read
vir.h `struct BoundRead` (kinds None, Class, Unindexed, BadIndex, Unmatched; contract in its comment), `bound_read(deref, id)`,
`bound_read_at(address, id)`, `bound_index_form(index, id, &c)` (the one index rule); built on member_root. READY-bound_read written 00:09.
Class = arg[i, i+c, i-c].m1..mk, Subscript or Add form; with steps the value is bool/int/enum/pointer. Unindexed = through an
argument, address names no bound variable. BadIndex / Unmatched = names it and is no class read: never unindexed.

## K2, K3: check.cpp
forall_classes_in, forall_first_class, forall_widened_read read through bound_read (Class only; the key stays (argument, c), no path).
forall_shape takes the matcher's answer (read.arg set: the pointer-argument branch; walks read.elem->b only). read_not_indexed_by_bound
takes the BoundRead. forall_multi_class, forall_node, every message text: unchanged. Removed the now unused mentions_bound and
forall_index_form. An Unmatched address is refused by the Deref rule (check.cpp ~10088): an address it passes (ForallArg, or
ElemAddr over ForallArg) is never Unmatched, so no new message was added.

## One behaviour difference, hand-built VIR only
A `p - i` element address whose index is i/i+c/i-c under a binder was counted as class (a, c); it is now BadIndex and gets the existing
"another form than `i`, `i + c` or `i - c`" text. check.cpp let such a read through in a `check` quantifier only (the arithmetic-form
refusal at the Deref case names requires, ensures and loop invariants). NOT reachable from C: the encoder refuses `*(a - i)` in a
quantifier's function (probe il-analyst-v/probe-sub/sub_wrong.c, sub_right.c, frozen/base/cerastes under memrun, both exit 2:
"pointer arithmetic, `p - i` in a `pure` function's body or in the function of a quantifier (M8, decision 0065 item 1)"). So nothing
unsound today. FOR il-analyst-L: the lowering's class branch computes the slot as the binder's (lower.cpp: the check/code class branch
and contract_read's) and does not look at elem_form; it must take only `Class` and raise an internal error on BadIndex.

## Remaining copies of the pattern in my files (search: every ForallArg / Deref-address test in check.cpp and vir.cpp)
- marked_reads (check.cpp 7532): not Part K (question 1963; F1a by root).
- Deref rule (~10088-10090), root test (~10216), ElemAddr contract rule (~10797): acceptance gates, not walkers of the key. F1a rewrites
  the Deref rule through bound_read (accept Class and Unindexed, refuse the rest).
- old_in_invariant (~12434): exactly `a[k]`; A2's.
- forall_shape's tail (~8204-8213): how to walk a read that is NOT through this quantifier's argument; identity with before.
- vir.cpp: none.

## Proof
- build: flock build.lock cmake --build build/cmake -j 12: exit 0 (tree also held il-analyst-L's lower.cpp in progress).
- scripts/format.sh --check: my files conform (lower.cpp, not mine, was reported at that moment).
- self-test (copy of the binary, memrun): 5615 lowering, 1792 rejection, 0 problems; `diff -rq base/st il-analyst-v/st` empty, 11230 files.
- regeneration (flock regen.lock, -j 4, 906 s): 17738 expected, 17738 written, missing 0; tools/cmpreg.py base/vpr il-analyst-v/vpr:
  35476 vs 35476 files, differ 0, only-first 0, only-second 0.
  CAVEAT: regen_vpr ignores CERASTES_FE from the environment (build/env.sh is authoritative), so the front end was the LIVE
  build/cerastes-fe, rebuilt by others at 00:14:51, ~3 min into the run. Both builds held my change; the result is not a proof of
  one binary. The final tree of Commit 1 needs its own regeneration and self-test (the others' edits came after mine).
- Not run: rejections / raw texts (no encoder-reachable message changes: argument above), both lints, any tests/ file.

# Audit D (M4.5f5 session 4, Part D): SNAP b657c280 against 007d2482 (saved by the orchestrator from the auditor's
hand-back, in substance; probes in /tmp/claude-1000/s/582702480661/scratchpad/p1, p3, p4, p6)

## Verdict
No blocking issue. Two should-fix, six notes. About 15 minutes of 30 used.

## The three attacks
1. The two guards are no weaker on any VIR kind: HELD. vir::Type::Kind has six values (vir.h:89-97); both rewritten
   sites (check.cpp:1356-1366, encode.cpp:36683) went from "refuse Array or Struct" to "admit Int, Bool or Ptr": they
   differ only on Void, where the new refuses (a subset). edg_payload_struct (encode.cpp:36555-36577) untouched. 64
   payload-member probes (40 C c23, 24 C++ c++20: enums incl. fixed-underlying and enum class, _Bool/bool, char types,
   char8/16/32_t, wchar_t, __int128, _BitInt, typedefs, function/incomplete/void/float/array/union pointers, int**,
   restrict, bit-fields, anonymous struct/union, unions, float/complex, cv/_Atomic/mutable, flexible array, nullptr_t,
   vector, _Alignas, packed, empty struct, reference, pointer to member, member function, ctor, static, base, virtual,
   default initializer, no_unique_address, class template) through base and frozen binaries with the silicon_timeout
   hook: stdout, stderr, exit, .vpr, .map byte-identical for all 64.
2. The text diff changes no control flow: HELD. encode.cpp: 36 literal edits, 4 comment edits (one block moved), one
   reject( call re-laid out with the same arguments (~7948), the dead default home (36285), the predicate at 36683;
   check.cpp: the predicate; selftest_cases60.inc: one new case and a comment. The default home is dead in both
   versions (both branches that set `why` set home = "M8", 36308, 36316). Raw rejection outputs base vs d2: 3399 files
   each, 124 differ, 177 changed line pairs, each keeping its count and "file", line N: error #tag: prefix; every changed
   base line carries an old phrase; no new line keeps one. Regeneration base vs d2: 9922 common .vpr/.map identical, 48
   new entries; d1 = d2. VIR self-test dirs differ only by partp_loop_rows_name_the_payload. frozen/ = audit build/ =
   main build/ (sha256), != base/bin. No inhale in d2. Lint test classes PayloadTests NestedShapeTests: 37 OK.
3. Pages and tests: HELD, with should-fix 1. Supported forms each have a verifying file (tree_contains(t->left, v):
   own_tree_callarg_borrow.c, own_tree_callarg_return.c, and probe V6; mutual disposers, payload, shelf, set holding a
   tree, written two-tree measure: the examples). "Not supported" / "false alarm" sentences match record 0073; no
   sentence lets a user believe an unverified program verified. Console blocks = test-mutator report 2. Quoted fragments
   occur in the maps. Twins and examples: one error at the expect line, cause removed verifies (own_tree_bst_shared_
   children, own_nodes_folders_add_after_dispose, own_payload_records_shared_rec, owning_payload_unwritten_error,
   permission_payload_shared_error with the page's fix; trees_dispose_no_descend_error descending verifies). Each new
   twin differs from its twin: file only by its cause. Extra probes fail closed (self-cycle n->left = n: permission;
   recursion on a grown tree: termination; a record freed then handed over: permission). own_tree_bst.c = port.md (T).

## Issues
1. should fix: memory.adoc:2624-2625 names `cerastes_live(c->rec)` in a loop invariant; no test or example pins that
   spelling (only cerastes_owns_block is pinned). Behaviour as the page says, fail closed: probe p3/V7_live_inv.c
   verifies; p3/V8_live_inv_freed.c (free before the loop) gives `:48: error: permission: enters this loop without
   `c->rec` pointing to a live object, which its invariant needs`. Fix: add the pair, or drop the spelling.
2. should fix (pre-existing, fail closed, outside Part D's diff): annotations/decreases_tree.c with `tree_both(t->left,
   u)` replaced by `tree_both(u, t->left)` prints "cerastes: error: Silicon reported an error that is not a known kind:
   Accessing predicate instance might fail ... PL_tree__0(p_t__0) (program.vpr@162.13--162.31)" beside the correct
   `termination` at the call (L35, note at L29), exit 3; the base prints the same. vpr line 162 is the `decreases
   PL_tree__0(p_t__0)` clause; the map has only a termination.failed row there. Existing twins own_tree_rec_other_tree*.c
   cover only the shapes where the measured tree is folded. Root cause not determined. Map it or pin it as a listed
   limit in its home row.
3. note: check.cpp:1365's third arm has no rejection self-test case (reachable only through the Kit with a Void member).
4. note: permission_payload_shared_error's "How to fix it" has no _fixed example (the fix verifies).
5. note: own_nodes_folders_wrap_inner_reused.c's expect moved L95 -> L97 with a reshape, on the orchestrator's choice
   under question 160 (new file; header records it; one error at L97).
6. note: the six reworded sites no test exercises (7867, 7932, 8137, 8582, 9094, 26800) checked by reading only.
7. note: docex-1/-2 FAILED, docex-3 OK; the repair is in SNAP.
8. note: compared s4/d2/rej-out (the frozen build), not d1.

## Not reproduced
The backend's exact substitution replay; rejections.py tag+line identity; the full run_tests of the new files in both
modes with native-ok; the whole lint test suites; the lint over the regeneration; docs build; format; mutation; check.sh.

# Audit K, report 1: Part K, the key of read classes and of the ghosts (snapshot be7433fb6e, S/k1-wt, against 104d615009)

**Verdict: PASS for C and C++ programs; nothing blocking, no UNSOUND in the snapshot.** No gate opened, no outcome, message, Viper byte or map changed in anything I ran, and I found no reader of either key left on the old one that matters today. **Two should-fix items (1, 2), both at hand-built VIR only, both fail closed.** Item 1 also shows that one sentence of record 0082's "Tables" is false for checked VIR.

## Findings
1. **FAILS CLOSED, should fix before Commit 1. The new "root is not a parameter" internal error ends in an uncaught exception.**
   `lower.cpp:17308` (`hvq_formal_root` < 0) returns before a ghost is filed on the leaf; `forall_expr` then has 0 states (`states_of`, 16354), so 0 trigger sets, and `low::forall_` throws `std::logic_error("a quantifier has at least one trigger")` (`lowered.cpp:204`). Nothing in `src/driver`, `src/backend` or `src/vir` outside the self-test catches it: the process aborts and the recorded internal error is never printed.
   Program (hand-built, `S/auditor-k/hand/h2.cpp`, case `getter_forall_result`, linked with each snapshot's own libraries): a getter whose `requires` is `cell(h) && forall(q, h)`, applied to the result in an `ensures`.
   - `check_program` ACCEPTS it: `check.cpp:14248` `result_ok` admits the result for any named parameter of a getter, also one its quantified clause takes.
   - base: LOWERED, with the ghost of the wrong formal: `hvq_f_f__2__p_z__0_post(q0)` stands for reads through `res` (`hand/base/getter_forall_result.vpr` L88, 100, 102; `z` is the unrelated formal 0). That is the fault Part K exists for, so record 0082's "no non-formal root reaches the ghost's key today" holds for C, not for checked VIR.
   - k1: `THROWN: a quantifier has at least one trigger`.
   Not reachable from C: the encoder refuses it ("a pointer argument of "get", which reads through it, that is none of ..."); 18 probes `p3/gr_res_*, gr_res2_*, gr_old_*`; `*n` as the argument is refused as a memory read (6 probes `gr_place_*`).
   *Closes it:* in `forall_expr`, after the joint view, return when a leaf has no ghost in `f__wf`; `check.cpp` refuses the result for a parameter in `quantified`; a self-test case for it.
2. **Should fix (coverage). No case pins the new `BadIndex` refusal or any new internal error.** The self-test's files are identical at base and k1, so none of the new branches runs in it. The `p - i` form under a `check` is cheap to pin: my case `check_local_sub` is refused by k1 in `check_program` and passed it at the base.
3. **NOTE, the `p - i` difference: confirmed, and smaller than reported.** At the base `check_program` lets `*(a - i)` through under a `check`, but the lowering already stopped it with an internal error ("a read through `p + i` or `p - i` in an annotation reached lowering"), so it was never lowered as `a[i]`. `p + i` under a `check` still ends in that internal error in both. From C: 29 spellings of an element through an address (`*(a - i)`, `(a - i)[0]`, `(&a[0] - i)[0]`, `*&*(a - i)`, `(-i)[a]`, ...) in 4 positions and 2 languages: every one that reads through a subtraction is refused, with the same diagnostic in both; the only one encoded holds it inside `sizeof`, beside `a[i]` (`p4/`).
4. **NOTE, a copy of the pattern that T-A does not list:** `fq_base_formals` (`lower.cpp:15958`) keeps its own `ElemAddr(ForallArg)` match and tests the root itself. Harmless now, and it finds the inner element of `p[i].x`. For F2 and F3 it skips a member or global root, and the call then meets the internal error "the pointer a quantified read subscripts is not a variable": fail closed, but session 4 must edit it. il-analyst-L names it; the record's list should.
5. **NOTE, record text:** item 3 says "the encoder and `check.cpp` refuse" an unmatched read. In a loop invariant only `check.cpp` does (`a[0][i]` over `const int *const *`, `p1/t_pci_sub0i_l.c`). For "As built". The comment above `BoundRead` in `vir.h` names check.cpp and lower.cpp and leaves out encode.cpp.
6. **NOTE, the encoder's counter test (`encode.cpp:29554`) sees a total loss only:** two counted reads of which the walkers find one pass it. Its comment ("anything else is a read that one of the two lost") says more than it does.
7. **NOTE for session 2:** `bound_read` answers `Class` with an empty path for a whole-structure read `p[i]` (documented in vir.h). F1a must refuse that value before a ghost of structure type is formed; today the encoder refuses the pointer to a structure (whether `check.cpp` refuses that whole read by itself: not determined, a hand-built case settles it).

## The five attacks
1. **A gate that moved: none found.** Structure pointers, member steps, second indexes, loads in the chain, globals, `const` arrays, rows, by-value members and the result, as argument or in the body: same tag, line and text. Hand-built (18 structure cases, 3 positions): refused in both with the same first message; some report 1 error where the base reported 2 or 3 (`struct_0_0`: 2, now 1), because `forall_shape` now recognizes the member read.
2. **Readers of the old key:** I listed every `ForallArg`, `Kind::Bound`, `roots[`, `.classes`, `wf_hvq_`, `"hvq_"` and root `index` use in the five files and read those a quantifier reaches; the others test for a `Formal` first or have nothing to do with a quantifier. Ghost roots come only from `hvq_formal_root` or a formal's own place key; names only from `hvq_name`; the two other tests of the name are on the prefix `hvq_`. Left as acceptance tests, not key readers: `check.cpp` 7532 (`marked_reads`), 10088, 12434; `encode.cpp` 28207, 29062.
3. **The key:** the name is injective by reading (the root ends in `__<n>`, a step in `_r<k>` or `_m<k>`; methods carry their id). (a) goes per key; (b) and (d) each look up exactly one key; (c) asks for two different formals, both root paths empty, equal leaf paths, one state and, for leaves, one structure type. With empty paths the map order is the old one.
4. **Internal errors:** none in any run from C. The type mismatch at one key is unreachable by reading: an argument's VIR type must equal the parameter's, and `Type` carries no qualifiers.
5. **`read_classes` in `forall_site_read`:** not reached. The forms that fold or choose keep both arms (`true ? 1 : a[i]`, `0 && a[i]`, `Z && a[i]`) or are not counted (`sizeof`, `__alignof__`, `__typeof__`: "reads no element"); comma, `_Generic`, `__builtin_choose_expr`, `__builtin_constant_p`, statement expressions, `noexcept`, `requires`-expressions and reference parameters are refused first.

## Reproduced
| What | Result |
|---|---|
| My probes, base against k1, up to Silicon (log, Viper and map compared): `p1` 1515, `p2` 294, `p3` 36, `p4` 316, `p4a` 84 (`p4`'s argument forms again, after a mistake in my generator), `p5` 424 runs | 0 differ, 0 internal errors |
| Every test and doc example that names a quantifier (528 files, each language of its `mode:` line): 981 runs, 632 encoded, 349 refused | 0 differ |
| V-0's regeneration, my own `diff -rq` of `S/base/vpr` and `S/k1/vpr` | 17738 `.vpr` and their maps identical; only the 5 new tests' files are new |
| Self-test output, `diff -rq S/base/st S/k1/st` | 11230 files identical |
| Hand-built VIR, 35 cases | only the differences in items 1 and 3 and attack 1; the emitted Viper of the other lowered cases is identical |
| The 5 new tests with `frozen/k1` and Silicon, c23 and c++20 (10 runs) | each exactly its `expect:` lines |
| `format.sh --check`; frozen checksums; `W/src` equal to the snapshot's `src` (00:54) | 175 conform; OK; equal |
| Invariant 4 | the `src` diff adds no `inhale`, `assume` or axiom |

`W`'s copy of `forall_unindexed_root_loop_wrong.c` differs from the snapshot's in one line (`[[maybe_unused]] int m`): I ran the snapshot's.

## Not looked at
- The refusals of tests with no quantifier (V-0's rejection comparison is to cover them; I did not see its result), `--strict-init` and `--strict-owner`, `run_tests.py`, the lint (its own audit).
- Code dead until session 2, read but not run: `_r`/`_m` names, `site_holds_leaf`, (c)'s structure test, the member-path internal errors.
- Silicon on any program but the 5 tests: equal Viper was taken as equal verdict.

Process: several of my shell calls began with `cd /`, against "never cd"; the session's directory stayed W and nothing was written outside `S/auditor-k/` and this report. No process of mine is left. Scratch: `S/auditor-k/` (218 MB; `gen*.py`, `run.sh`, `corpus.sh`, `sum.py`, `hand/`).

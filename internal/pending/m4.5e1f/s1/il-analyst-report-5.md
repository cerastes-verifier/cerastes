# il-analyst (5th instance): Part C, structure copies take the least (record 0081 item 5)

Done 2026-12-27T03:22Z. Side worktree s1/cp-wt (base 5c124b9177). Patch: s1/il-analyst-5/partc.patch (src only: src/vir/lower.cpp,
src/viper/selftest_cases108.inc; `git -C W apply --check` applies to W's tree now at HEAD 625f0fa821). emit.cpp and lowered.h not
touched. No counsel call.

## Before code (record item 1 (b); T-A section 8)
Source slot always a local: yes (`src_name`, a fresh temp, assigned once; lower.cpp 8387-8390 before the edit; no offset).
Copy's statements lowered once per path: yes. `array_copy_stmt` has one caller (stmt(), 24848); stmt() lowers each VIR statement
once (24715/24719, 24803, 25258, 33109, 36180); lowered vectors are moved, the only copies are split rows (33064-33070) and a
call's `c.after` (23075). A second lowering would take fresh temps and numbers anyway. No path writes it twice or over an unbound
source.

## Built (lower.cpp)
- `array_copy_stmt`: where `fn_.uneven && !fn_.in_walk && !may_be_read_only_place(source) && !many_read_atoms({suffix})`, one least
  statement for v_<sfx>, one for d_<sfx> over [0, N) of the bound source slot, directly before `rd`'s binding; `rd` := min(lm_v,
  lm_d). Otherwise today's text, byte for byte.
- Three member functions shared with the calls: `least_statement` (both builders go through it, the marked row's own receiver and
  range), `many_read_atoms` (question 1917's test, taken out of `least_here`), `may_be_read_only_place` (the peel of
  `may_be_read_only`). Calls' text unchanged (self-test).

## Proofs
- Build with -Werror clean; format.sh --check conforms.
- Against T-C's spike files (s1/il-analyst/tc/*.inhale.vpr): copy_int and copy_kinds byte-identical; copy_forms differs only in
  `self()`, which calls no keeping function and so keeps today's binding (the spike's script wrote into every method).
  Planning's copy_after_keep has 2 statements in the T-C form (its own .min.vpr is the older two-inhale form).
- The four programs verify (3.1 to 4.7 s). Smoke probes (`assert !(N > 0)` after each method's last statement): 1 of 1, 1 of 1,
  3 of 3, 3 of 3 reported, no other error (s1/il-analyst-5/emit/).
- Self-test: 5568 cases, 1717 rejections, 0 problems; against s1/d2/st: 26 new files (13 cases x vpr+map), 0 others differ.
- The 13 new `least_copy_*` through run_tests.py -j 1 under memrun: 13 passed (s1/il-analyst-5/silicon-run2.log). The first run
  had 2 failures: the loop case's kept `int *x` could be a slot of the source, so the LOOP ENTRY row (session 2, item 6) failed; the
  case now keeps a `char` (a program change in my own new case, no expectation of an existing one).
  Cases: copy (+smoke), wrong_value, other_kept (+smoke), loop_body (+smoke), two_members (+smoke), no_keeping_call (+smoke),
  two_ranges_first_slot, pointer_local_first_slot.
- s1/tools/unleast.py over the copy emissions against T-C's base files: rc 0 for copy_int, copy_kinds, copy_forms.

## The time rule (1917) holds for copies: not fast, so not widened
Wrong programs, one run at a time, load 3 to 10; "with" = minform.py --copy over the new binary's text; base = what is emitted now
(its error is the false `permission` at the copy, the other's is the planted false check). s1/il-analyst-5/time/.

| program (copy of `*s` beside) | base | with the statement | limit 1.5*base+10 |
|---|---|---|---|
| reads(*q), same struct, array + int | 3.8 s | 37.1 s | 15.7 s |
| reads(*q), same struct, array only | 2.9 s | 17.7 s | 14.4 s |
| reads(*x), reads(*y) (two cells) | 25.7 s | no verdict in 280 s | 48.6 s |
| reads_range(p, n) | 5.5 s | 26.4 s | 18.2 s |

## Needed before Commit 3 (not mine)
1. **The lint does not admit the copy form** (W's and cp-wt's): record item 7 (5) is not built. `lint_least`'s view must take the
   bound slot `B` itself as the first slot (`perm(B.f)`, no offset_of), and `array_copy_call_problem` must accept `rd` over the
   `lm`s. Today every copy emission with a statement is refused (s1/il-analyst-5/lint.log, lint-W.log): the lint-owner's part;
   the 13 new self-test files will fail the self-test lint until it is in.
2. selftest_cases108.inc's count pins (test_run_tests.py, check.sh floors) rise by 13 lowering cases: test-mutator/edg-backend.

## Notes
- A `const` structure of static storage is refused by the front end today (`#cerastes-unsupported_declaration`, "a `const` struct
  global ... S15"; il-analyst-5/ro/cg.out), and a read-only block must be a one-dimensional array, so no such source can be built.
  The clause is in the code; the reachable path (a source through a pointer local in a function that holds a literal) is the case
  `least_copy_pointer_local_first_slot`. For S15's merge: `may_be_read_only_place` is where a const struct source is decided.
- No case drives the `in_walk` exclusion for a copy (the walk case of Part A covers calls only).

## Second pass: Audit C's C1, the copies' wider time rule (question 1919's standing answer)
Done 2026-12-27T04:35Z. Patch s1/il-analyst-5/partc2.patch (src against refs/tmp/e1f-s1-d2; applies to W's tree). The p1 form stays at
refs/tmp/e1f-s1-p1.

**Rule as built** (`many_field_atoms`, lower.cpp, copies only): no statement where `requires` holds two or more atoms of the copied
field: `reads`, `owns`, `reads_range`, a string atom, an element atom (`owns(p[i])` too: written `owns`), by cell or array part,
once per atom, the source's own included; an `owns_range` is not counted. `OwnsBlock` and `live` hold no value and are not counted.
Calls keep `many_read_atoms`, untouched.

**Measured first** (frozen d2 against frozen p1, `cerastes verify`, two runs each, one at a time, load 15 to 31; wrong programs, a
false check after the copy; s1/il-analyst-5/time2/, times.log). Every p1 run reports the planted check.

| program | d2 (s) | p1 (s) |
|---|---|---|
| local source beside `owns(*x)` (int) | 32.8, 31.3 | 38.6, 38.5 |
| local source beside `reads(*x)` | 33.8, 32.0 | 39.5, 38.5 |
| local source beside `owns(*e)` (struct) | 46.3, 46.4 | 49.9, 49.9 |
| local source beside `reads(*e)` | 45.7, 42.2 | 48.9, 45.5 |
| malloc'd source beside `owns(*e)` | 34.2, 34.8 | 41.0, 40.5 |
| malloc'd source beside `reads(*e)` | 38.2, 47.3 | 45.9, 46.5 |
| global source (`reads(g)`) beside `owns(*x)` | 17.0, 12.2 | 16.6, 16.3 |
| Audit C's t9 (`owns_range` beside `reads(*s)`) | 8.8, 17.0 | 13.8, 23.1 |

**Choice:** the source is NOT counted as an atom of its own: a local (and a heap) source beside one atom is inside new <= 1.5 x
base + 10 s in every pair, so the rule is "two or more atoms in `requires`". (A global source's `reads(g)` is such an atom, so a
global source beside one more keeps the first slot, though that one program measured inside the rule.)

**Self-test:** `least_copy_other_kept` now fails at the copy with no statement (its smoke twin removed: two cases fewer files);
new `least_copy_owned_output_first_slot` (`*d = *s` under `owns(*d) && reads(*s)`: first slot) and `least_copy_beside_owned_range`
(+smoke: an `owns_range` is not counted, two statements). 5570 cases (+2 on p1's 5568), 1717 rejections, 0 problems; against the
p1 run's files only those cases differ. The 15 `least_copy_*` pass through run_tests.py -j 1.
**Tests:** s1/il-analyst-5/flips.txt: 3 of the 16 change text, 2 of them their expected line (`..._pointer.c` verified ->
permission @ L27; `..._pointer_vacuity.c` check @ L28 -> permission @ L27). The three emit d2's bytes; the other 13 emit p1's.
Build -Werror clean; format --check conforms. Not run: a whole-corpus regeneration; Audit C's own wrong programs (their header
h.h is not on disk) - with a second atom their copies now get no statement by the rule.

## Third pass: the copy's own destination is not counted
2026-12-27T04:59Z. Patch s1/il-analyst-5/partc3.patch (src against refs/tmp/e1f-s1-d2). W/src and cp-wt/src equal for lower.cpp and
selftest_cases108.inc.
**Rule** (`copy_object`, `many_field_atoms(lent, destination)`): an `owns`/`reads` atom with no steps and no member path whose key is
the destination's is skipped. The destination and the source are identified as written: member and `[0]` steps over a pointer
parameter never assigned (address never taken), or over a global; a local object for the source. The atom is skipped only where BOTH
places are identified and differ, so a source that may be the destination's object (a pointer local, a loaded pointer, `*p = *p`)
keeps every atom counted. That source condition is mine, narrower than your wording: "the source's own atom counts".
**Self-test:** 5573 cases, 1717 rejections, 0 problems; against st2 only: `least_copy_owned_output_first_slot` removed, renamed
`least_copy_owned_output` (+smoke, verifies); new `least_copy_third_atom_first_slot`, `least_copy_assigned_output_first_slot`.
The 18 `least_copy_*` pass in Silicon.
**By emission against frozen p2** (il-analyst-5/flips3.log; all 26 W `struct_array_copy*.c` plus cp-wt's `..._pointer_first.c`, both
modes): 4 files change, 0 -> 2 statements: `_after_keep_pointer`, `_pointer_gone`, `_pointer_vacuity`, `_pointer_first`; the other 23
byte-identical. With the new build all four meet their headers in c23 and c++20 (verified; permission @ L36; check @ L28;
verified). So the two expect flips of the second pass are undone.
**Old programs:** of S/d2/vpr's 65 files with a `copy_arr_` call, 0 are among the 230 with a method that calls a keeping contract
(keepers.py; il-analyst-5/copyfind.py), so no old program can change.
Note for the test-mutator: test-mutator-e/files-final.txt (18) does not match W's copy tests (W has `_pointer_vacuity`,
`_pointer_local_gone`, the plain ones; `_pointer_first` is only in cp-wt).

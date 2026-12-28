# Audit D: order D (M4.5e1f session 1, Part D), 2026-12-26

Read: `d0..d1` (lower.cpp `call_atoms`, the self-test, the tests), record 0081 items 4 and 8, 0060 item 8, t-a.md section 5, il-analyst-report-3.md. Binaries: base = a1-wt/build/cerastes (= frozen/a1), new = d-wt/build/cerastes (= frozen/d1), both compared with `cmp`.

## Verdict

- **No unsoundness; nothing blocking for the verdict of a program.** I found no wrong program that verifies: every probe that exits 1 on the base exits 1 on the new binary, and the first wrong call keeps its line and category.
- **But the answer to the question is "yes, a wrong call can report nothing now".** A wrong call after a first wrong call in the same function loses its error, and so do later errors of other lines and categories (S1). The base printed them. "Only how many errors Silicon prints for a wrong call changes" (0081 item 4) and "No" (il-analyst-report-3) are not true as written. This needs a decision before Commit 2.

## BLOCKING

None.

## SHOULD-FIX

**S1. A failed moved row ends the path where the failed shape row was assumed; later errors of the function disappear.** `src/vir/lower.cpp` 20265 to 20285 (`owned_first`, step "1."); record 0081 item 4.
Silicon goes on after a failed pure assert as if it held (encoding.md 1025) and ends the path after a failed marked row (S43 G2). Where the shape row fails but its assumption makes the marked rows true (a symbolic count or offset over an array of known length), the base reported the call and went on. The new order stops there. Reproduced, `auditor-d/p/maybe_null.c` and `auditor-d/p/later_hidden.c`:

| Program | Base | New |
|---|---|---|
| `int b[2]; ti(g, n); ti(b, 3);` (g global, 4 long; `0 <= n`) | permission L26, **permission L27** | L26 only: the second wrong call reports nothing |
| `ti(a, n); a[n] = 1;` | permission L33, **out-of-bounds L34** | L33 only |
| `t(a, n); return 1 / z;` | permission L12, **division-by-zero L14** | L12 only |
| `u(a, k, 2); t(b, 3);` (`-1 <= k`) | permission L31, **permission L33** | L31 only |

- Fail closed: exit 1 in each, and the hidden error comes back when the first call is mended.
- Record item 4 covers only the definite cases ("the shape row used to end the path alone"), and the text of question 1901 did not name this cost.
- For a range of scalars the owner's gain is mostly nil: the base already printed one error for the forwarder, because the two texts are equal (`p/scalar_gain.c`: same output on both). F7 is the exception.
- To settle: either accept it and say so in item 4, in 0060 item 8 and on the user page, or choose another form. One to weigh (not tried): keep the base order and let the driver drop a marked row's error where the same atom's shape row is reported at the same call. That covers F4 to F6 and keeps the later errors; F7's second error, a separation row, would stay.

**S2. Item 4's list of what a wrong call no longer prints is too short.** It names "a call wrong in two owned atoms". A later CELL atom's error of another category is hidden too: `p/two_mistakes_uninit.c` (`t(p, n + 1, &u)`) printed `permission` and `uninitialized` at L13, now `permission` only. So are the separation rows (F7).

**S3. The shape row at an offset has no must-fail case left (invariant 2).** In the base self-test 10 cases fail at a call's shape row at an offset; in the new one 0 (counted by script over st-base and st-new). `tests/memory/negative/ptr_spec_range_offset_neg_k_wrong.c`, the pin of `0 <= k`, now fails at the marked row, since `q[-1]` is not held. Shown in Silicon on a copy of its emitted text with `0 <= k` taken out of the call's row: still the one error at the marked row, so the mutant survives (`out/mut_negk.vpr`). I found no other test for it. Without the conjunct the tool stays fail closed: on the programs below Silicon's own precondition check fails (`out/mut_offs.vpr`; exit 3 for a user). Two programs that do fail at the shape row, one `permission` each on both binaries (`p/offs.c`, callee `owns_range(&p[k], n)`):
- `t(&p[2], 2, -1)` with `p[0..n)`, `5 < n` held: every cell is held, only `0 <= k` fails;
- `t(p, 0, n + 1)`: an empty range past the end, only the length bound fails.

**S4. The user page is wrong for structures (invariant 8).** `doc/modules/ROOT/pages/memory.adoc` 1201 to 1205 says that an array one element too short gives "calls `fill`, which needs to own `v[0..3)`, without owning it", and that the message names the member where a called function kept it. Now the too-short array names the member as well: `p/rows.c` L13 prints "... `v[0..3)`, without owning it (the member `x` of every element)". `error-messages.adoc` 670 to 677 has the plain text only; it stays right for scalars.

## NOTES

1. 0060 item 8 still says "The built order is pinned by `s44_b_*_orderB*`"; for `owns_range` the built order is now `s44_b_*orderD*`. The header of `s45_r_orderB_fwd_built.vpr` says "in the BUILT rows".
2. For a null pointer to a range of structures the text now names the first member. Item 4 says so; it reads oddly but is decided.

## The briefing's questions

- **Do the moved rows need the shape row?** No. Base, count and offset are bound in the setup loop before "1." and the rows read only these locals. With `count <= 0` the marked rows hold vacuously and the shape row still fails where it should: null with 0, a negative count, `k = -1` with 0, an empty range past the end (`p/guard_neg.c`, `p/offs.c`: same lines and categories on both).
- **Guards.** `if (g)` has no map entry but cannot fail: `encode.cpp` 28592 to 28611 refuses a range atom's guard that reads memory; `reads_heap` (`vir.cpp` 2482) counts an application and an instance as reads; division is the total `c_div`. `p/g_div.c` (guard `n / d == 2`, `d` may be 0): `precondition` on both, no exit 3. The path where the guard is false goes on (`p/guard_two_paths.c`, `p/rows.c`).
- **Element atom, offset, string atom, rows, overlap, owned beside read:** same line and category on both (`p/reads_given.c`, `offs.c`, `str_owned.c`, `rows.c`, `overlap_*.c`, `same_read_owned.c`); structure and row texts change as item 4 says.
- **`E()` for `write`:** the base passed the same null amount for an owned atom; the emitted rows are equal character for character.
- **Least statements:** `p/keep_owned.c`: the owned rows stand before the statements, and the statements directly before the amount's binding.
- **`unorderd.py`:** it moves lines and the comparison is byte for byte with the base, map included, so a changed, dropped or doubled row cannot pass. Its only made text is the `if (g) {` / `}` around a pair. I checked this with a script of my own: over all 354 changed self-test programs the lines other than marked rows are identical in order, the marked rows are the same multiset, and every line keeps its map entry; 0 exceptions.
- **The 26 programs not restored:** the reason is right, their bodies pass the same check. 20 have another expected row (first marked value row; same category, file, line and column), 6 have fewer `expect:` lines.
- **The three index values (29U,16U twice; 26U,12U):** right. The header's row has the same text and map entry as the base's. The same holds for all 198 changed programs that keep their expected rows; t-a.md's 17 and 14 were wrong.
- **Tests:** in the diff only F4 to F7 lose `expect:` lines, F6 two and the others one; the other changes are comments, plus the new pair.

## Runs (one at a time, all through memrun)

- 17 probes of mine on both binaries, all with a verdict. Beside them: `cnt_div.c`, stopped by me on the base (nonlinear, over 3 minutes); `ok_mix.c` and `ok2.c`, no verdict in 90 s on either binary; `cpp.cpp`, refused by both (C++ classes: M7).
- 83 test files with the new binary, in the driver's default mode, against their `expect:` lines: 83 as expected, 22 of them positive. F4 to F7 and the new pair are among them. By script, 48 negative sources with several `expect:` lines have owned or whole-array marked rows at a call; 47 of these were run.
- Two Silicon runs on hand-edited copies (S3).

## Not checked

- `tests/long/memory/negative/merge_sort_array_flip.c`, the one of the 48 not run (S1 can only flip a test with several errors in one function). The negative tests with one error, apart from the few run.
- `unorderd.py` over the 17,226 corpus programs (no regeneration of d1 yet), c++20 mode of the tests, the lints on the new order (item 7 (4) is not in this snapshot), the time of large programs.
- Whether the lint's offset rule refuses the mutant of S3. Right programs that mix a guarded owned range with several cell readers (`ok_mix.c`, `ok2.c`: no verdict on either binary).

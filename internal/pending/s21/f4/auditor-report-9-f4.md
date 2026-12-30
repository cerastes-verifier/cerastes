# Audit of F4 (record 0087 item 3), refs/tmp/s21-s1-f4 = c0e290ea74 against 6ae35522f3

## Verdict: BLOCK
- **Wrong program verifies: none found.** 15 wrong programs, all refused with exit 1 on f4 and on the base.
- **Right programs that the base verifies and f4 refuses: 12**, in two shapes, all with a false `uninitialized`.
- New exit 3: none (no exit 3 in any run, either build).

## Blocking
**B1. A block moved in from another structure.** `src/vir/lower.cpp:5555-5561` (`fill_flag_starts`). The site is null at the
entry, or may be. The loop moves in a block that was filled before the loop, and an `int` member is stored by name. The base
starts the flag `true`; f4 starts it `false` and loses the later read. Smallest case, `p/r67_out_and_back.c`: `s` holds a
filled block (or null, if `malloc` failed) and the loop is `struct buf u = s; s.data = NULL; u.n = i; s = u; u.data = NULL;`.
Then `*s.data` is read: base verified, f4 `uninitialized @ L31`. Also `r10` (member move), `r11`, `r36`, `r65` (`s = t`),
`r12` (swap of two structures), `r37` (read in the next iteration).
Earlier reads missed it: `f06r_move_in.c` moves from a plain `owning` pointer local, which the base refuses too. The advisor's
report 1, finding 3 (N1), named the moved-in case and says a flip is to be repaired, or pinned with the owner's acceptance.

**B2. A store inside an expression.** `lower.cpp:37868` (`stores_type`) looks only at `Stmt::Store`. In `s.n = *s.data = i;` the
outer store is by name and the inner one, through the pointer, is an `Expr::StoreE`, which is not seen. On the base the outer
store happened to give `true`. `r02`, `r61`, `r62`, `r71` (`s.n = (*s.data = i) + 1`), `r08` (`if (.. && (*s.data = 7) == 7)`):
base verified, f4 `uninitialized`. The other order, `*s.data = s.n = 7` (`r60`), verifies on both.

Cause, confirmed: in all 12 the base's and f4's C23 .vpr differ only in `wef_i_0__0 := true` against `:= false`. c2 (the
parent) verifies r02, r10 and r67, so the flips are this change's. All 12 ran natively without a report from ASan+UBSan or MSan
(clang, C23), where the wrong w01 and w21 are reported by MSan.

**Possible repair (by reading; not built, not run).** Widen only the second arm, the one behind `stores_type(.., false)`, so no
flag can go from false to true against the base. Let it also hold (a) where the loop has a `StoreE` of the pointee's type
through a pointer value, and (b) where the loop calls no function that gives a block of the site's pointer type without values
(an `ensures` site whose mode is not `Plain`, such as `malloc`'s result). The F4 pin calls `malloc` in its loop, so it should
still start false. What (b) leaves: a loop that both calls `malloc` without a store through a pointer and moves a filled block in.

## Should fix
- **S1. The page text would be untrue.** "Copying a structure that holds an owning member beside an integer member no longer is
  [a limit]" holds for `struct_copy_int.c`, but r11, r12, r36, r65 and r67 are such copies and become false alarms with f4. The
  `s = make();` sentence is right: base and f4 both report `uninitialized @ L39`.
- **S2. Record 0087 item 3** matches the code on what counts by name and on the two kinds of callee. It does not say that only
  store statements are looked at (B2), nor name the moved-in block (B1); "what it can lose is the proof of a later read" is
  true but hides that whole programs flip. Correct it with the repair, or list both as limits.
- **S3. Tests.** None of the 12 new or changed tests moves in a block from before the loop or stores inside an expression. Add r67, r11 or r12, and r61, with
  must-fail twins (w21 is one for the move).

## Notes
- **N1. Soundness by reading.** `wef_`/`wea_` are used only in `flags_kept_entry` (the invariant) and `flags_kept_row` (the
  back-edge row), with the same guard in both. A false start weakens both alike, and a read asserts the cell's own flag. No
  inhale, assume or axiom is added to lower.cpp.
- **N2. `wea_`.** In my five programs with an array member it starts false on both builds, and the base also refuses the right
  ones (r50 to r52), so this hunk made no difference in anything I ran. No self-test case pins it.
- **N3.** A pointee that is a structure (r20, r21, r23 to r26) is refused by both builds: an older false alarm, no flip.
- **N4.** A call through a function pointer with a contract type counts as a callee (r34 verified on both, both modes).

## Runs
All here, through memrun, `--timeout=280`; V = verified, U = `uninitialized`, R = rejected (exit 2). Logs and .vpr: `out/`.

| program (`p/`) | mode | base | f4 |
|---|---|---|---|
| r02, r08, r10, r11, r12, r36, r61, r62, r65, r67, r71 | C23 and C++20 | V | **U** |
| r37 | C23 | V | **U** |
| r01, r04 (`calloc`), r06, r07, r32, r33, r40, r42 (inner loops), r60, r66, r69, r70 | C23 | V | V |
| r34 (function pointer) | C23 and C++20 | V | V |
| r20, r21, r23 to r26, r50 to r52 (right) | C23 | U | U |
| r13 / r41, r35 / r64 / r30 (right; refused by both) | C23 | leak / permission / lifetime / function-type | same, r13 adds U |
| r03, r05, r22, r31, r63, r68 | C23 | R | R |
| w01 to w13, w20, w21 (wrong) | C23 | U | U |
| tests: struct_copy_int / given_read_false_alarm | C23 | U @ L34 / U @ L39 | V / U @ L39 |
| r02, r10, r67 on c2 | C23 | V (c2) | |

What the wrong programs cover: w01, w02 a structure copied by name over an unfilled block; w03, w04 swaps; w05 a callee that
gives an unfilled block; w06 a callee that fills another cell; w07 to w09 a filled block replaced; w10, w11 nested loops; w12,
w13 array members; w20 a function pointer; w21 an unfilled block moved in.

## Not run
C++20 for r37, for the wrong programs and for the right ones that did not differ; the 10 other new tests; the self-test; a
corpus comparison. Unions, compound literals, globals as the site's owner and `goto` out of the loop were not probed. `memcpy`
and `memset` into an `int` block are rejected by both, so they cannot flip.

# Re-read CL2: the lint's fixes after Audit CL

Auditor: soundness-auditor, M4.6 session 5. Round: 05:02Z to 05:14Z, 2026-12-18.
Lint under audit: `build/m4.6/s5/audit-cl2/scripts/lint_viper.py` (c8671ac2, `refs/tmp/m4.6-s5-cl2`). "Previous" = `build/m4.6/s5/audit-cl` (d84676d9, `refs/tmp/m4.6-s5-cl`). Line numbers are in the fixed file.
Marks: [R] = read in code or in output I produced this round; [I] = inferred.

## Verdict

**PASS** (blocking 0).

- Each of the three items is now refused: Audit CL's own accepted variants and every neighbour I built. [R]
- The 236 emitted literal files lint clean. [R]
- I found no text that the previous snapshot refused and the fixed lint accepts. [R]

## Blocking

None.

## What was decided, with the evidence

**1. Audit CL's accepted variants.** I rebuilt all 98 of its files from its variant definitions (`auditor-cl/b1.py` to `b4.py`): 196 files, byte-identical to the ones it linted (`n.out`, line 1). Both lints ran on them from their own worktrees, token check on (`recount.out`, first table). [R]

| Item | Variants | Previous | Fixed |
|---|---|---|---|
| Blocking 1, a run dropped whole | `c02`, `c14`, `c20` | accepted | refused, by the new rule (:19259) |
| Blocking 2, a value row's `offset_of` | `a04`, `a12`, `a12b`, `m05` | accepted | refused ("the value row 0 of the group ... is not ...") |
| Item 3, held only through return rows | `c05` | accepted | refused (4 problems: `requires`, `ensures`, the run) |
| Should-fix 4, `main` as a holder | `e01` | accepted | refused (:19438) |

The fixed lint still accepts 8 of the 98: the 4 unmodified bases, `c21` and `c34` (`ensures false`, should-fix 5, left unchanged on purpose), `c30` (`assert LIT_2() != null`, which Audit CL called indistinguishable from a real use) and `l30` (a loop with no group, Audit CL's note). None is one of the three items.

**2. Neighbours.** 34 new variants plus rebuilds of `c05` and `e01` (`n.py`, files in `v/`): the fixed lint refuses all 36; the previous lint accepted 5 of the new ones (`recount.out`, second table). [R]

- Item 1, 13 variants. Refused by the new rule: the end-of-body run of a void holder dropped (`n1h`), its return's run dropped (`n1j`), both (`n1m`), the run moved after the `goto` (`n1n`), a return through a label put between `assert false` and `label l_end` (`n1g2`), a return that jumps past the end run (`n1k`). The previous lint accepted `n1h`, `n1j`, `n1m`, `n1n`, `n1g2`.
- Item 1, ways to write a return that the new rule's regular expression would not see. All are refused by older rules, in both lints: a one-line `if (true) { goto l_end }` (`n1a`), `goto l_end;` (`n1b`), a label on an `assert` line (`n1c`), `assert true goto l_end` (`n1d`), a `goto` split over two lines (`n1l`), all by record 0067 item 17; a second label after `label l_end` (`n1g`), by record 0067 item 15.
- Item 2, single-occurrence sweep, in-process, no token check (`sweep.py`, `sweep.out`): every `LIT_a()` on every line replaced, one occurrence at a time, by another declared literal and by an undeclared one. 1753 mutants over `lit_shared_callers.c.c23.vpr` (632), the fixture `lit_globals.vpr` (1022) and `emitted_keeping_holder.vpr` (99). **None accepted on a `program_start` row, a `requires`, an `ensures` or an invariant.** Five accepted, all body lines; see note 1. A second pass over the invariant rows alone of `lit_base.vpr` and `lit_globals.vpr`: 244 swaps each, none accepted (`sweep2.out`).
- Item 3, 7 variants: `c05` with a look-alike row as the only use (the liveness row at `write / 4`, the value-permission row at `write / 4`, `perm(...) > none`: `n3b`, `n3c`, `n3d`), a single `LIT_2` return row in `f_a` (`n3e`), a `LIT_2` row appended to `f_a`'s run (`n3h`), a run in `main` (`n3f`), a run in a `__wf` method (`n3g`). All refused by both lints. `n3e` drops from 4 problems to 1 and `n3h` from 3 to 2, as the ruling implies: the row no longer makes `f_a` a holder of `LIT_2`, and the run rule refuses it.
- The map pin (the lint-owner's fix 6, which removes three conditions), 13 variants on a return row's entry: no entry, another error id, a second entry, the same entry twice, the reason dropped or added, another category. All refused by both lints. The fixed lint reports one problem fewer on 8 of them: the generic map rules alone now refuse those. So the owner's claim that the generic rules cover what was removed held for every case I tried.
- `main`: `program_start()` as the second statement (`ne1`) is refused by both.

**3. The emitted corpus.** The 236 `.vpr` files under `edg-backend-c3/vpr` that declare a `LIT_` function: "lint_viper: 236 files clean", rc 0, 25 s, token check on (`litcorpus.out`). The corpus is the one Audit CL read (file times 19:55 local, before its variants). [R]

**4. Nothing newly accepted.** Over the 98 files, the 38 of `v/` and the one of `v2/`: no file with problems under the previous lint and none under the fixed lint. The five body swaps of note 1 have 0 problems under both. [R]
By reading the diff (`git diff refs/tmp/m4.6-s5-cl HEAD -- scripts/lint_viper.py`, 5 hunks): the regular expression is narrower; the run rule and the `main` rule only add refusals; the holder set (:19363-19364) only shrinks, and every line it skips is a row of a run that R5a checks at the same share `L + 1` (:19447), or, in a `__wf` method, falls to the generic `LIT_` rule (`n3g`). [R for the code, I for "only"]

## Notes (none blocking)

1. **Five body-line swaps are accepted, by both lints.** In the hand-written fixture `lit_globals.vpr`, in methods that hold both literals: `v_q__0 := LIT_2()` and `v_p__0 := LIT_1()` with the other literal (lines 286, 428), and the bounds row at line 328, `assert !(((offset_of(LIT_1()) + 1) < 0) || (len(block_of(LIT_1())) < (offset_of(LIT_1()) + 1)))`, with any one of its three names swapped. The first two are another program. The third is an `assert`, which Silicon checks and does not assume, so it states no fact [I]. Not a regression. The body rule pins `loc(block_of(LIT_k()), offset_of(LIT_k()) + i)` to one literal but not the `offset_of` / `len` pair of a bounds row.
2. **A void holder may end in `assert false` in place of its end-of-body run** (`v2/n1i2_...`, with a hand-written `missing-return` map entry): accepted by both lints. This is the exemption at :19265-19266; it is not tied to the method returning a value. Any path that falls to the end must then prove `assert false` [I]. Not run through Silicon.
3. No emitted c23 file with two literals has a literal loop invariant (0 of 65, `sweep.out` line 1), so the invariant swaps ran on the hand-written fixtures only.

## Reproduced, and not

- Reproduced: `LiteralBlockTests` on the snapshot, "Ran 38 tests in 43.904s OK" (`litblocktests.out`). The 236 files clean. The snapshot's `lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py` and `test_lint_mutate.py` are byte-identical to the worktree's current files (`cmp`). [R]
- Reproduced in part: the owner's "the previous lint accepts, this one refuses" for the three items, through Audit CL's variants and mine, not through `lint_mutate.py`.
- Not run: the whole of `test_lint_viper.py` (2423), `test_lint_mutate.py`, `test_viper_tokens.py`, the `lit-*` battery of `lint_mutate.py`, the 11606-file corpus, the owner's 35 weakened conditions, Silicon on anything, criterion (d) against the base lint at 96cf3b3e (this round compares with the previous snapshot only).

## Three mistakes of mine, corrected in the figures above

- My first counts read only the lines that start with the `.vpr` path. The lint reports map problems under the `.vpr.map` path. So `n.out` marks four map variants "REGRESSION" (`nm2c`, `nm2d`, `nm3a`, `nm3b`) and shows `nm3c` as accepted by both. All five are refused by both. **`recount.out` is the table to read, not `n.out`.**
- `n1i` (the `assert false` case) was refused only because my inserted line had no map entry; `n1i2` replaces it.
- I started `LiteralBlockTests` with `setsid` at the top of a command list; it detached and ran alone for 44 s. No other lint of mine ran in that time, and it had ended before my next lint.

## Files and processes

Scratch: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s5/auditor-cl2/`: `n.py`, `sweep.py`, `sweep2.py`, `recount.py`, their `.out` files, `oldv-*.out`, `n-*.out`, `n1i2-*.out`, `litcorpus.out`, `litblocktests.out`, `rebuilt/` (Audit CL's 98, rebuilt), `v/` (38), `v2/` (1).
No repository file edited. No file under `audit-cl2`, `audit-cl` or `auditor-cl` is newer than my start (`find -newer`; `git status` does not run in the snapshot worktrees because `third_party/edg` is a symlink there). Every lint ran with `CERASTES_JOBS=1`, one at a time. No process of mine is running (checked 05:13Z). The two mutation lanes were not touched.

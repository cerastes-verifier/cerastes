Verdict: NOTHING BLOCKING. Every wrong text of AL2 (F1's three, F2's) is refused now, and F3's shape admits nothing unsound. Two should-fix: S1, the same wrong rows with the two ghosts exchanged CONSISTENTLY still lint clean and Silicon then verifies a division by zero; S2, the new rule refuses right texts that the base lint accepts (fails closed). No verdict of the tool rests on the lint: S1 takes a fault of the lowering.

# Audit L1 (Opus): the lint's fixes F1 to F3 (diff 1e0bce93cc..22507685, scripts only)
Lint read: sha256 3dc96c6e (the snapshot's, the checkout's and `$W/scripts`'s are the same file). Base lint: `$S/base-wt/scripts/lint_viper.py` = `1e0bce93cc`'s, ef4e1c0b. Line numbers: the new `scripts/lint_viper.py`. [R] = output I produced; [I] = inferred.
Under `$S/audit-l1/`: harness `h.py`, edits `t1.py`, `t3.py`, `t4.py`, `t5.py`, scans `order.py`, `order2.py`, `t6.py`, own programs `c/` to `c5/` (emitted by `frozen/base` through the hook: `v/`), edited texts `e/`, Silicon logs `sil-*.log`, test runs `j/`.

## Blocking
None.

## Should fix
**S1. A consistent exchange of two tied ghosts is clean (F1 and F2 alike).** [R] `ro_element_ghost_problems` takes a ghost's place from the ties alone (`places`; `own_cell` returns `term == places[ghost]`), and nothing holds the ties to the body, where the ghost stands for the read.

| text (`e/`) | from | edit | new lint | Silicon |
|---|---|---|---|---|
| real | `part_sp/ro_keep_owned` | none | clean | 3 errors, as it must |
| `x1` | the same | ties `(A == B) ==> (e1 == e0)`, keep row on `e1` | clean | **verifies** |
| `x2` | the same | ties `(B == A) ==> (e0 == e1)`, keep row on `e1` | clean | **verifies** |
| real | `part_sp/ro_keep_hvq` | none | clean | 1 error, as it must |
| `h1`, `h2` | the same | the tie exchanged in either way, `hvq_..(i) == hv_e1_pre` | clean | **both verify** |
| real | `v/h4.c23` (a structure's owned range beside a `reads` range) | none | clean | 3 errors |
| `r4` | the same | as `x1` | clean | **verifies** |
| `r5`, `s2x` | `h4`, `v/s2.c23` | as `x2` | clean | not run |

 - The base lint passes them all too: no regression, the fix stops one step short. Three rows (F2: two) must be wrong together, which is what ONE fault in the lowering's map from reads to ghosts would give.
 - Fix, tried as a scan (`t6.py`): in a definition check with a keep row or a quantified tie on a tied ghost, the ghosts' numbers must stand in the order in which their places first stand in the body. It reports all 7 exchanged texts and none of the 48 other such checks (the 149 tagged files of `base/vpr` with an element ghost, my programs, the fixtures of `part_*`).
   Without that restriction 3 real checks break the order (`order.py`: `real_c_copy_ptr_c23`, `real_dcopy_through_pointers`). "A tie's first ghost has the lower number" holds in all 88 real checks with ties, but catches only `x1`, `h1`, `r4`. The scan is a heuristic; the full anchor is the body's asserts read against the method's own clauses, each read replaced by its ghost [I].
 - Neither mutation class makes an exchange: a class for it belongs with the fix.

**S2. New false refusals: right keep rows that the base lint accepts (fails closed).** [R] A `const` STRUCTURE with a two-dimensional array member or a member that is an array of structures, read at a variable index in `requires` and `ensures`: `v/d7`, `v/g3`, `v/g8` (`K.a[i][j]`, `K.a[1][j]`), `v/g6` (`K.q[i].y`): new 1 report each, base 0: "neither its type nor a tie".
 - Cause: `ro_kept_member`'s `core` takes the block `block_of(p)` or `GB_x()` only; the lowering prints `loc(block_of(loc(member(loc(GB_K(), 0), k), 0)), offset_of(parent_of(..)))`. `ro_kept_base` would accept that block.
 - Tried (`t4.py`, end): one more alternative in the regex, `block_of(loc(member(loc(GB_x(), 0), k), 0))`: the four are clean, and five others stay clean. Not run against the suites. Sound: the block is a member of a tagged `const` block, and `blocks` still checks the tag [I].
 - lint-owner's report calls its refusals of right programs "the same on the base lint, keep rows not among them": not so for this shape. No file of the tree has it (0 reports on the 149), so the first such test turns `check.sh` red.

## Notes
- N1. An UNTIED ghost (its value range differs from every other's) is held to its cell by its range row alone. `e/u1` (`const unsigned char T[3]` beside an owned `int` range: the keep row moved to `p[i]`'s ghost AND that ghost's range printed `0..255`) is clean, and Silicon verifies it (the real text: 3 errors). This is AL2's N2 (a range is that of any field of the file); the keep row alone moved (`t3.py` U0) is refused. S1's order rule does not see it.
- N2. `ro_lent_guard` writes each read of a guard as `@h`, so two guards that read different cells look alike. Not reachable today: a `reads_range` whose guard reads memory is refused by the front end (`c4/h1.c`: M8, decision 0060 item 4) [R]; a guarded one-cell `reads(*t)` beside a table is refused by the lint [lint-owner's report, not run by me]. It needs a look when either opens.
- N3. `mut.log` starts with "200 ROWS NOT READ: the battery misses them": not looked into.

## Questions
1. AL2's texts and one step away [R]: refused are always true (`self`), the table's cover on another ghost (`retarget`), the owned range's own cover (`pcover`; for an owned structure too), `== null`, `== p` with no share, a negation, a doubled `||`, another block's cover, a folded block test over another cell, two keep rows' ghosts exchanged, one tie of two exchanged. A guarded share (`v/s1`, clean unedited): guard dropped, the other share's guard, `true`: refused.
   Clean and harmless: the `reads` range's cover over the owned cell (true as a statement: such a cell would be shared). Clean and wrong: S1, N1.
2. F3 [R]: 21 edits of `ro_other_arg`. Refused: K `true`, dropped, or-ed, grown, C's cover again, or about another cell; C `true`, negated, or-ed, or about another cell; either read of another cell or field; another zero; arithmetic behind the group; the form doubled. Clean: C's bound widened, C dropped, own parentheses, the whole read of another element (another contract). Each of these still reads the one cell, whose permission Silicon asks for. K keeps the reader's own check.
3. Weaker [R within its reach]: 627 random token edits of tagged files (`fuzz.py`, two seeds, 150 s each): 0 refused by the base lint alone, 3 by the new one alone. A small sample. By reading, the new `ro_keep_condition` accepts a subset of the old forms, and `ro_paren_other_arguments` is the only widening [I].
4. S2. Of the 46 texts emitted from my programs 33 are clean under both lints, 4 (F3's shape: `k2`, `k3`, `k8`, `k9`) under the new one alone, 5 are S2's (`d7` in both modes), and 4 (`a2`, `a9`: a one-cell atom beside a table) are refused by both, as listed.

## Reproduced
- 0 reports on the 149 tagged files of `base/vpr` that have an element ghost; `KeepRowOwnerTests` with `ElementTieTests` 23 tests OK; `RoArrClassTests` 6 tests OK.
- The two new mutation classes over lint-owner's list of 90 files, in part (time limits): 96 of his 120 `ro-arr-keep-condition` mutants and 40 of his 56 `ro-arr-hvq-tie` mutants, all refused.
- Audit J's owed test, with the frozen base binary: the positive verifies in c23 and c++20; the wrong twin gives division-by-zero at lines 24, 33 and 43 and nothing else, in both modes: the three claims on `T[0].x`, whose value 0 makes each one wrong. Both files need F3's fix: the base lint gives 4 reports on each of the four texts, the new one 0, so they belong in the same commit.

## Not reached
The two suites whole (3438 and 219 tests: lint-owner's claim); `base/st` under the unedited lint; the rest of `base/vpr` (files with no tag or no element ghost); the rest of the mutants; C++ sources of my own beyond the C programs compiled as c++20; `check.sh`. 14 prover runs in all (10 of Silicon alone, 4 of the verifier), one at a time through `memrun`; none left running.

# mutator-lane2 report 2 (M4.5e3 session 5): the mutation lane of Commit 7, complete (00:02Z)

**No wrong program verified with any Viper as emitted. No soundness hole.** (M/out/VERIFIED_*: MUTANTS that verify, that is killed mutants.)
M = W/build/m4.5e3/s5/mutator-lane2. Report 1 (same directory level) has the method and base. New since it: `guarded_wrong` added, weakenings, facts, off-by-one.
Base: frozen/asm; Viper regenerated from W's tests at 23:01Z (guarded_wrong at 23:52Z), c23 only; bases of all 16 must-fail files as their headers. 2 runs.
Lint: W's final, blob 16854e8e57. No tree file changed, nothing built, no counsel call. No process of mine is left.

**Corrected 00:08Z.** (a) The draft's "as headed" and lint verdicts were on its text before I removed two double blank lines; corrected below.
(b) `two_counts_wrong` (added 23:48Z) had not been run: it is now, with weakenings for it and `guarded_wrong`; 17 must-fail files. Counts below include them.

## Numbers (M/mut/*.jsonl; "passing" = a row that passes in the base, not run)
| what | recorded | result |
|---|---|---|
| row and clause drops (own, drop01, drop2), 17 must-fail files | 182 | 74 killed (lost or verifies), 2 only add an error, 97 passing rows (75 not run), 8 one-conjunct drops the row survives, 1 sibling row of E |
| `check` local | 101 | must-fail files turn red: stale 8/8, other 2/2, early 17/23 (13 lose or verify, 4 add), one less 12/24, zero 15/24; positives: dropped, late 10/10, four/more 8/10 |
| weakenings, up to 8 per kind (item 2) | 275 | 1 new error, 128 passing, 146 survive: the 141 of the first 15 files (54 guard-true, 69 stronger by polarity, 18 weaker of a conjunct that does not decide the row, a sample of each group read) and 5 of the two added files (all read: stronger or not deciding) |
| off-by-one in the weakening direction on failing rows (viper_mutate's is textual, strengthens inside `!(..)`) | 18 | MAX of the count's `+ 1` in requires, ensures, check, loop; unsigned under 0; index upper bound: all killed. The 11 that survive are sides the twin cannot reach (MIN of `+ 1`, MAX of `- 1u`, index -1) or rows of E |
| facts of the positives' f__wf (item 3) | 43 | 1 needed (forms `f_divided`, the tie, L58); 42 change nothing |
| facts of the must-fail f__wf | 52 | 29 nothing lost or new, 23 no expected report to lose |

## The count's own row kinds (kinds.py + kinds_own.py): 26; 11 exercised, 15 not
- 3 the lint refuses (the permission row's other three provenance wordings).
- 12 the lint admits (PER_KIND 4 instances each, M/lint/kinds.jsonl):
  - 10 backed by another row of the same read (by reading, not by a run): element count through a pointer (forms, adds, outside: 4 body, 2 wf), the loop-invariant
    rows of an element count (3: the framing row), the framing row of a loop over a local a callee kept (Audit CL N3: the flag line).
  - 1 older: `calls _, which reads _` in f__wf (member arrays; in pure_member_wf_precondition_wrong's file, passing there).
  - **1 with nothing behind it in these files: `signed _ subtraction may overflow` in f__wf** (only the `forms` positive has it). General overflow path, the `+` of
    it is exercised; whether an older test elsewhere fails on the `-` was not searched. Lint does not ask for overflow rows (item 11 has that).
- `check` local: the lint refuses dropped, late, early, stale, zero, four (all 232), and ADMITS `(L.v_T) - 1`, `+ 1` (84 of 84) and another compound over the same
  read (3 of 10 `other`): it does not compare the local's arithmetic with the source. Held by the twins (one less: killed 11 times; no kill needed from the lint).
  Worth a clause in item 11 next to "a constant for it", with check_wrong L118's line as carrier, if it is not already meant there.

## Draft (not landed; M/drafts/forall_argument_reads_row_kinds_wrong.c)
`*n - 1` in a requires (overflow L17) and `p[2]` of a two-element range as a `check`'s count (out-of-bounds AND permission L28; the permission line was added after
the first run). scripts/run_tests.py on W's build: c23 and c++20 PASS (00:04Z); its Viper lint clean; its 3 failing rows (c23), dropped one at a time, each lose
their error. No positive twin written for it (its `twin:` names roots.c). Recommended: land it, or at least `at_requires`.

## Not run
c++20 mutants; the whole tree's must-fails for the 12 lint-admitted kinds; lint of the weakening and drop survivors other than the kinds above.

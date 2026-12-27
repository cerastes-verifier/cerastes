# Audit GL4 (Opus): the lint's last fixes, c5 = 5e4a0a2b24 (diff from fb360787da, scripts only)

Lints: new = 90308cc1 (c5), gl3 = 2a3bdb50, C3 = dc0364ec, each pinned from git under `$S/audit-gl4/{new,gl3,c3}/scripts`. Silicon: the pinned jar, one run at a time through `memrun`. Every claim is output I produced [R] unless marked [I].

## Verdict
**Nothing blocking.**
**The one question: against Commit 3's lint, no case found. Against gl3, by the letter yes, one shape (F1):** an UNTAGGED file with two faults at once, a wrong member length and no usable witness entry. Commit 3's lint accepts it too, and gl3 refused it only through the side effect that broke the red fixture. It is the untagged rest of GL3's S2 (should fix). A three-line rule closes it, tried.

## Should fix
**F1. The path rule is silent in an untagged file when the global's entry is missing or names a type with no allocation** (`scripts/lint_viper.py:20971` `lint_facts_row_member_paths`, `:21442` the measure). Its docstring leaves such a global to `lint_facts_row_witness`, but that rule runs only in tagged files (`lint_witness_needs`, `if tagged:`).
Program: `struct In {int b[5];}; struct Q {int a[3]; struct In in;}`, mutable static `M`, `a` at 5 in all rows (GL3's `nestU-a5`), claim `M.a[4] == 0`.

| file (`edits/`) | new | gl3 | C3 | Silicon |
|---|---|---|---|---|
| `nestU-a5-asis` (entry right) | refused | clean | clean | verifies (GL3's run, not repeated) |
| `nestU-a5-noentry` | **clean** | refused (1) | clean | **verifies** (7.0 s) |
| `nestU-a5-entry-struct_9_Z`, `-struct_1_R` (undeclared types) | **clean** | refused (1) | clean | not run: differs from the row above in the comment only |
| `nestU-noentry` (lengths right) | clean | refused (1) | clean | fails at the bounds row, as it must |

 - Fix, tried (`fix.diff`): in an untagged file with a structure allocation, a global of the facts row with a member length other than 1 needs an entry that names an allocated type. It refuses the three clean files above.
 - It fits: in 24,055 files (`pg2b` vpr and st, `scripts/testdata`) no global, tagged or not, has such a length without a declared entry (`fixm.txt`). `WitnessTests`, `AuditGL2Tests`, `AuditGL3Tests` and `S16EmptySplitTests` pass with it (53 tests). Not run with it: the two whole suites.
 - Home if not taken now: question 380's entry, with the docstring corrected.

## The brief's points
1. **`ro_empty_split`: harmless where it is accepted.**
 - Its one caller only keeps a holder's pending rows alive (`:25624`); no assumed row reads it. A body, `else`, a tail after `{ }`, `&& false`, `.d_int` and `old(..)` are refused by all three lints.
 - "An expression" (`lvloc(block_of(v_p)) == lvloc(block_of(p_p))`): C3 refuses it in a tagged file (2 reports, the window rule); gl3 already accepted it, so it is not new in this diff. `ro_split_wrong` with it still fails its own assertion in Silicon.
 - A file without a read-only object: the window rule does not apply. All three lints accept that split, a name split, a loaded one and `if (0 == 0) { }`, and refuse a body with `inhale`.
 - Loaded pointer: `const_stat_struct_lend_loaded_wrong` (C23) is lint-clean and still fails its assertion in Silicon; so it does with two more loaded splits added (that file the lint refuses).
 - A name inside `lvloc(..)` or `loc(..)` is not checked against the method's `Ref`s (`edits/sp-*-lv-undeclared`: clean); Silicon refuses the file, "undeclared identifier".
2. **S1: closed.** 28 conditions on `wfj` (`a2.py`): every respelling of the own address is refused, 8 of them clean in gl3. Clean in both: the lowering's own `p == K.m`, and `K.m == loc(member(p, 1), 0)`, which is the older "formal's ghost tied to no side" (GL3 S1). That one is still open and needs a home (M8 or a question).
   **S2: closed where the entry names an allocated type;** else F1. Respelled roots (`(0 * 1)`, `(1 - 1)`, `loc(block_of(..), 0)`) are refused by the facts row's own shape rule, in all three lints: the fixer's [I] "checked by (k, N) only" is no hole. An array of structures with a nested array member is refused by the encoder.
   **"Not reported twice" hides nothing** [R, read]: a line is skipped only after question 380 has reported it, both rules read every allocation whatever table a run selects, and both messages hold "(question 380".
3. **The untagged measure: as Commit 3's.** Its question 380 read nothing of `program_start`, so the skip removes only what S4 added.
 - `witness-*` mutants, 24 of the 541 untagged files with a global entry, scope `trusted`, 260 mutants: 0 clean in new and refused by C3. 2 clean in new and refused by gl3 (`struct_member_array_struct_global.c`, witness comment dropped, or its type bogus): F1's first half, harmless alone.
 - `oob*`: refused, all but `oobHK-5-othertype` (the listed admission).
4. **All 675 earlier edits, my run:** 0 clean in new and refused by gl3; 12 newly refused. Clean in new and refused by C3: 76, all clean in gl3 too, so none comes from this diff.
5. The four test classes above pass on c5 itself (53 tests).

## Not reached
The two whole suites and the corpus lint (the fixer's logs say OK and 0 files; I read the ends of the suite logs only). The regenerated fixtures against `g2b`. A first mutant run of 70 files hit its own 280 s limit without a result; the 24-file run replaces it. No process of mine is left.

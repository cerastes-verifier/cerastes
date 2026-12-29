# Re-read EL3 (Opus), S15 session 6: the lint's last repairs before Commit 10L, refs/tmp/s15-s6-el2 to the working tree, scripts only

**Verdict: PASS with one should-fix, which is a sentence in the notes and not code. Blocking: none.**
EL2's S0 and S3 are closed, S1 and S2 are closed for an edited text, S4 but for one call (N1). No wrong program verifies through this diff, and I found no right text that it refuses.
Read: lint_viper.py sha1 66ababa4, lint_mutate.py 0bafee56, test_lint_viper.py d0b091c2 (the same at the end of the read). No verifier run. Paths are under S/audit-el3/.

## Blocking
None.

## Should-fix
**F1. The new rule sees an edited text. It does not see a lowering that freezes late, and `internal/notes/s9.md` ("Late freezes") says otherwise.**
- The words "is a `const` object" are written only where the lowering has already lowered the freeze: `const_object_of` asks `frozen_here(a->var)` (`src/vir/lower.cpp:6511`), and `freeze()` fills that set as it writes the rows (`:6569`). If the encoder names a later statement, or the lowering
  freezes late, the store in front is lowered with the plain words ("writes `u.id` without owning it: ..", the same as an initializer's store), and the rule has nothing to read.
- Shown: `late3.py silent` moves the freeze and takes the words out of the map. `cm_carr_late_all` behind its last store, and `cm_carr_late_part` behind `id` and behind the whole array, are lint clean. With the words in the map all of them are refused.
- So S1's and S2's shapes still pass for the very fault the note speaks of ("It takes a fault of the lowering, and only the lint could see it"), and "What still passes: .. only stores into members that are not `const`" is true of edits alone. Record 0078's sentence holds by its letter.
- What stands in front of that fault: the encoder's `place_freeze`; `check_program` (`src/vir/check.cpp:6578-6602`: same block, nothing but writes into the local between, so a program's own direct store passes there); the self-test `const_arr_noinit_store`, whose VIR is built by hand, so it tests
  the lowering and not the encoder; and the source pair in `internal/pending/s15/s6/noinit/`, which no suite runs (question 1562).
- Repair: say this in `s9.md`, and in half a sentence in the record. No code now. A rule that sees the fault needs a mark of its own in the map or the text (where the declaration ends): M8.

## Notes
- **N1.** `lint_mutate.py` without `--classes` over a folder without a text still ends with rc=0 and checks nothing (`none_ran = .. if asked else []`). EL2's S4 asked for an error whenever no mutant ran at all. The other three calls of S4 are rc=2 now.
- **N2.** "Read through any binding" (the comment at `loosely`) and the test's name "through any temporary" say more than the code does. Clean in e2, el2 and now: the row at `write` through a name that is neither `t__N`, `fz__N` nor a decay `ga_g` (`v_t__0`, `tmp__0`, `ga_zz`), and
  `ga_g__0 := t__98` behind `t__98 := loc(GB_g__0(), 0)`. Older than the diff. No harm by reading: the loop's entry asks more than a global has.
- **N3.** The words stand in three places (`lower.cpp:6538`, `lint_viper.py` `CONST_OBJECT_SAID`, a literal in `lint_mutate.py`) and nothing ties them. The lint's fixtures are kept texts, so a new wording in the tool would leave the rule without effect and its tests green. The C++ self-test pins the words (`selftest_cases105.inc:107`, `selftest_cases107.inc`), so a change is noticed there; a comment at `but_const` that names the lint is enough.

## The three questions
**1. The new rule.**
- S1 and S2: of EL2's 23 clean edits 20 are refused now. The other 3 (`n1` f3, f8, f12) have only stores into `count` or the like in front of the freeze; the first store into the `const` member stands behind it (`show_edits.py`).
- Every message of a store into a `const` member: 30 spellings of a store into a member, a nested member, an array member or an element (`&(&u)->id`, `&1[u].id`, `(int *)u.tag + 1`, `++`, `+=`, `[0]`, ..; p/, vpr/) lower, and each row has the words. 141 mutants of `freeze-moved-down` over my 41 texts: 0 clean. A freeze moved behind every later store in turn (`late3.py`): refused behind each one into the same object's `const` part.
  The callers of `but_const` are the scalar store, the structure store, the copy of an array member, `free` and `owning`, and the `owns` lend; the last two are calls with the local as an argument, refused by the older rule.
- None of an initializer's: by construction (F1's first point: the local is not in the set until its freeze is lowered, and it is frozen once).
- Right texts: initializers that store into another `const` object or read one, two and three locals in one method, a loop body, `do`, a `switch` with a `break` in front of the declaration, a forward `goto`, shadowed names, an index read from another `const` object, C and C++ (r/; 11 lower): all clean.
**2. `loosely`.** It can only add a refusal. It is asked where the strict reading gives None, and that row was skipped before; what it finds leads to `continue` or to the refusal for a root `GB_`, never to `strip`. Bound twice, `null` in front, renamed `fz__`: refused again (`loose.py`). A right text would need a loop's row at `write` on a global's `const` leaf, which none has.
**3. The tests.** Nothing is weakened. `test_the_freeze_moved_behind_a_store_that_must_fail` is still one test for each rule. With one rule switched off at a time in a copy:

| switched off | red |
|---|---|
| nothing | none (89 tests) |
| the new rule | that test, and `test_a_freeze_behind_a_store_into_a_const_member_is_refused` (both cases) |
| the older "a second store into one cell" | that test, and two others |
| `loosely` | `test_a_loop_row_at_write_on_a_global_is_refused_through_any_temporary` (two of its three cases; the third is the strict reading's) |

S0: the added text gives `call-sum-interval` its site, and the real lint still has to refuse every mutant.

## Runs
| what | result |
|---|---|
| `TestFrozenLocals`, `ConstLeafTempRootTests`, `ConstArrayLeafTests` | 89, OK |
| `OrderDClassTests` (S0); `VerdictTests`, `CallClassTests`; `ArgClassTests`, `CmCarrClassTests`, `CmClassTests` | 4, 18, 10, OK |
| every text of Part E's build (`S/e2/vpr`) with a `cerastes:const-leaves` word | 442, 0 with problems |
| every distinct text under `build/` and `scripts/testdata` whose map has the words, mutants left out | 403; 71 refused, by el2 too with the same counts, none by the two new refusals (most are texts older than the word on `alloc_arr_<E>`) |
| a list over Part W's build (`S/w1/vpr`): `const` leaves, loops over globals | 754 names: 37 refused, all Part W's `loop_owns` and `const_member_loop` texts, whose lint is not in the tree; 11 names were broken by my list and not read |

## Not reached
- The two whole suites (they run already). The lint-owner's 3587 texts were read in its log (0 with problems), not run again; the first three rows above overlap with them.
- That Silicon refuses N2's row at the loop's entry: by reading only.
- F1 with a real fault built into the encoder or the lowering: shown on the text and by reading, not with a build.
- 17 of my probes are refused by the tool as they stand (11 of them: a whole-`const` local without an initializer; the others: a jump into a block, a `case` behind such a declaration, ..), so those shapes have no text to lint.

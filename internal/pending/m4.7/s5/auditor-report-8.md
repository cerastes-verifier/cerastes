# Re-read N2 (M4.7 session 5): Audit N's fix (object 596e7230, frozen n2f) and Part N1's lint

**Verdict: 1 blocking, in the lint only. The fix in `src` is clean: no blocking, no should-fix.** 1 should-fix, 8 notes. No wrong C program verified. Read-only audit, 17:52Z to 18:21Z.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = W/build/m4.7/s5, P = /tmp/claude-1000/s/390942999864/scratchpad/audit-n2 (tmpfs: copy what is to be kept).
I wrote no report or state file: my role forbids writing in the repository tree, so this text is the report.
Lint audited: W/scripts/lint_viper.py, sha256 e86788842876ec88..., unchanged from 17:53Z to 18:20Z. `S/lint-owner-d-report-1.md` did not exist; `S/lint-owner-d/n1.diff` is not the tree's diff against 93c75ed0, so I read the tree's own diff (544 lines).

## Blocking

**B1. A second copy of the unit's liveness permission, on a clause line of its own, passes the lint in a method with an instance over a place; Silicon then verifies a wrong body.** [R]

- **Where:**
  - W/scripts/lint_viper.py:9403, `lint_place_lists`: `own = any(same_viper(c, form) ...)` accepts every leaf that is the unit's liveness, guarded or not, and counts none.
  - W/scripts/lint_viper.py:7271-7273, the list rule that counts a unit's liveness for a plain instance: it builds `insts` from `PRED_ACC_RE` only, so a list whose instance is over a place hits `if not insts: continue`.
  - W/scripts/lint_viper.py, about :7063-7070, the clause rule: `normed.count(...) != 1` looks only inside the clause line that holds the instance.
- **What passes** (extra line inserted before or after the unit's clause, in `requires` and in `ensures`; 7 contract clauses in 5 programs):
  - guarded `(n.v != null) ==> acc(lvloc(block_of(n.v)).lv, write)`: 28 of 28 mutants pass, nullable and non-nullable predicates alike;
  - unguarded `acc(lvloc(block_of(n.v)).lv, write)`: 20 of 20 pass at the nullable predicates; 8 of 8 are refused at the two non-nullable ones.
- **Effect:** the `requires` holds the pointee's liveness cell twice (`write + write`), so it is infeasible for every non-null `*n` and the body verifies vacuously. That is the hazard of record 0069 item 4 and 0076 item 14, and item 16's "never an unguarded liveness `acc`".
- **Demonstration** (both of my Silicon runs, through `S/tools/memrun`, command line as `viper_mutate.py`'s with `--exhaleMode=2`):
  - `P/demo/wrong.c`: a place function with no caller and `CERASTES_CHECK(1 == 0)` under `if (*n != NULL)`; Viper from n2f.
  - Control, `P/demo/wrong_orig.vpr`: `Silicon found 1 error`, `Assert might fail. Assertion (1 == 0 ? 1 : 0) != 0 might not hold. (wrong_orig.vpr@54.12--54.35)`.
  - `P/demo/wrong_guarded.vpr`: the same file plus one line after line 40, `  requires (p_n__0.v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(p_n__0.v_ptr_struct_0_node)).lv, write)`, map shifted by one line. New lint: 0 problems (maps on, token-level check off). Silicon: `Silicon finished verification successfully in 6.85s.`
  - `P/demo/wrong_unguarded.vpr`: lint 0 problems; not run under Silicon.
- **The plain rules refuse the same line.** Beside a plain instance (`pred_rec_get_nodes`), base lint and new lint both report "the unit's liveness permission `p_rest__0!=null==>acc(lvloc(block_of(p_rest__0)).lv,write)` stands 2 times in the `requires` of the method, once for each instance it belongs to", and for the unguarded line "a liveness permission in the `requires` of a method that holds an instance that is no unit's own ...".
- **What it is not:** no encoder output has this line (32 generated programs and 16 self-test cases lint clean), and callers of such a method fail at the call. It is the lint's positive-identification gate that has the hole.
- **Fix (lint-owner):** count the own-liveness leaves of the list in `lint_place_lists`: exactly one, in the form the predicate's nullability asks, in the instance's clause. Or let the list rule at :7271 take the place instance into `insts` and `want`. Add a `lint_mutate.py` class for "the unit's liveness on a clause line of its own" (the existing `place-live-unguarded` mutates inside the unit only) and a `test_lint_viper.py` case.

## Should fix

**S1. The lint refuses the Viper of the positive test `tests/memory/pred_place_cells.c`.** [R]
- Both the pre-registered copy and W's copy at 18:20Z (they differ at line 49) give 1 problem with Viper from n2f: `...vpr:524: method pg_nodes_count__0__wf: a requires that names the liveness cell is the pure lines of a block atom at an instance's argument ...`.
- This is Audit N's note 8 (a unit with a getter and a global), now met by a test of this part. It fails closed, but the lint gate of `check.sh` would be red on it. The other 31 generated programs are clean.
- Not determined: whether W's current binary writes the same Viper as n2f for it. Linting W's `build/vpr` of that test settles it.

## Part 1: the fix (`git diff refs/tmp/m4.7-s5-n1 refs/tmp/m4.7-s5-n2 -- src`, 252 lines, read in full) [R unless marked]

- **Encoder** (S/n2f-wt/src/backend/encode.cpp:11100-11109): 47 probe contracts, each in C23 and C++20 (94 runs, no Silicon; `P/genp.py`, `P/res_pairs.txt`). Verdicts are the same in both modes.
  - Accepted: 13 (pair/pair, pair/lone, lone/pair, pair/nothing, nothing/pair, the pair split over two attributes, with a result binder, value-only clauses beside, lone/other-predicate create, the contract on a prototype only, repeated on prototype and definition).
  - Refused by the new text: other place, other predicate, plain and result's instance in the other list, in both orders, with and without a binder, parameter at index 0 and 1.
  - Refused by older rules: lone atom of another place, lone atom beside a plain or result instance, a second instance in one list across attributes, cross `owns(*m) && nodes(*n)`.
  - Split across a prototype and a definition: the front end's error #3607 (7 probes), so that pair of lists cannot arise.
- **`check.cpp`** (S/n2f-wt/src/vir/check.cpp:5156-5179): every (`requires`, `ensures`) pair of instances with either over a place must be the same callee and the same place parameter; a list instance counts as not a place. Read only; it cannot be reached from C because the encoder refuses first.
  - Self-test re-run from `S/frozen/n2f` into P/st: `5137 lowering cases ..., 1563 rejection cases checked, 0 problems`.
  - The 5 `placerej_lists_*` cases demand the text "the two lists name one place", which only the new message has.
- **Nothing that item 13 names is refused:** the 23 positives of `S/part-n-tests/tests/memory` and both doc examples produce Viper in C23; 22 of the positives and `predicate_place.c` in C++20 (`pred_place_starred.c` is `mode: c23`).
- **The two must-fail tests** `pred_place_reject_other_list_{plain,place}.c` give exactly L50 and L58 in both modes. They are untracked in W at 18:20Z, so invariant 2 holds only if they land with the object.
- **A text is the only other change:**
  - `lower.cpp` changes message strings only; the emitted row is the same expression.
  - `S/n1f/st` against `S/n2f/st`: no `.vpr` differs; 16 `.vpr.map` differ, all `place_instance_*`.
  - Viper of 3 accepted probes is byte-identical between n1f and n2f.
  - No `inhale`, `assume` or axiom added.

## Part 2: the lint. What ran [R]

Mutants of real Viper, new lint in process with the token-level check off (as `test_lint_viper.py` runs it) and no map, so no kill comes from a misaligned map. Every unmutated copy is clean, except `pred_place_cells`, which I excluded. Scripts: `P/mut.py`, `mut2.py`, `mut3.py`, `mutp.py`, `mutp2.py`, `lintdrv.py`; results in `P/res_*.txt`.

| Batch | Mutants | Killed | Survivors |
|---|---|---|---|
| 12 programs of `S/part-n-tests` | 3361 | 3163 | 198 |
| Extra clause lines, non-nullable units, 4 more programs | 1050 | 872 | 178 |
| Functions that give a list up (exemption `false`) | 24 | 24 | 0 |
| 6 self-test cases `place_instance_*` | 958 | 910 | 48 |

- **Killed, with the rule's own text** (sampled one per class):
  - separation row dropped at a call and at a return, commented, moved after the held row, after the liveness row, before the cell row, behind the call;
  - separation row on `block_of`, of another cell, value or both, guard weakened five ways, `assume`, `inhale`, under `if (false)`;
  - held row and cell row dropped or weakened;
  - in the contract: liveness line unguarded, halved, `wildcard`, doubled inside the clause, dropped, of the cell;
  - instance halved, doubled, guarded, plain second instance;
  - `owns` halved, dropped, guarded, doubled, after the instance; liveness amount `write`;
  - instance over another formal or the result;
  - snapshot constant, from another cell, without `perm`, `old`, dropped, twice, at the top, before the rows, a store before or after it, used elsewhere;
  - exemption over a re-read, two values, `true`, a local, another name; bound dropped, weakened, re-read;
  - getter over another pointer, in a clause and in a row; guard `true`; framing row dropped;
  - method without a body, and an instance added to a bodiless method: the lint still says so.
- **Survivors:** B1's 48; the classes of notes 1 to 3; 2 mutants of mine that did not hit the unit (note 4).
- **Loosened rules against a plain instance:** 411 mutants of 8 `pred_*` programs of `S/n1f/vpr`, base lint (93c75ed0) against new.
  - Base refuses and new accepts: 0.
  - Both refuse: 345. New refuses and base accepts: 18 (a stray `exm_P` snapshot).
  - Both accept: 48, all the held row at a call dropped or weakened (note 1).
- The base lint refuses all 32 place programs; the new one accepts 31.

## Notes

1. The liveness row of the unit at a call and a return is not demanded for a place (244 survivors: drop, `> none`, other pointer, false guard). For a plain instance neither lint demands the held or liveness rows. This is the lint's stated policy (lint_viper.py:263: "Silicon's own checks back them; `viper_mutate.py` keeps their presence"); the new module text for places does not claim the liveness row either. I did not run `viper_mutate.py`.
2. Older than N1: an extra pure clause line is not judged. 112 survivors: `requires false`, `n == null`, `perm(n.v) == none`, and `lvloc(block_of(n.v)) == lvloc(block_of(n))`, which assumes the self cell. On a plain method base and new also accept `requires false`, `x == null`, `lvloc(..) == lvloc(..)` and `perm(x.f) == write`. The first two a user can write.
3. Older than N1: with the only place instance taken out of a give-up function's `requires` and its liveness line kept, the method is an ordinary `owns(*n)` method with a stray guarded `write` liveness conjunct. Base and new both accept it (2 survivors).
4. `nn_nonnull_drop` (2 survivors) replaced a `!= null` in the well-formedness conjunct, not the unit's own leaf: not a test of the unit.
5. `lower.cpp`:10592-10670 build texts from `i.arg`, which can now be empty for a row "in words". Those are list-predicate rows. Texts only. [I]
6. A list instance (`v == NULL || cerastes_owns_block(v)`) in the other list is refused by both layers by reading; no probe. [I]
7. The fix object touches no test and no page; W's status at 18:20Z shows tests and pages arriving untracked.
8. `S/lint-owner-d/final.log` (20047 files of k1, 0 newly refused) taken as reported.

## Not reached, not determined

- The token-level check (a JVM), `test_lint_viper.py`, `test_lint_mutate.py`, `lint_mutate.py`, `viper_mutate.py`, `check.sh`: not run.
- Mutants of C++20 Viper, of the other 10 `place_instance_*` cases, of `S/part-n-tests/two`: not made.
- `lint_pg_applications`' place guard and the `__wf` ghost rows: read, exercised only through the getter mutants.
- il-analyst-f's 260-run and 1144-file comparisons: not re-run.
- B1 through the real CLI with the token check on: not run; the token check compares leaves and has no rule on liveness lines. [I]

## Process

- 2 Silicon runs (7 s each), at most 4 Python processes, no process of mine left.
- Two commands began with `cd` into the scratchpad or used `env -C` there; none into a worktree.
- Nothing written under W; W's status changed during the audit through other agents.

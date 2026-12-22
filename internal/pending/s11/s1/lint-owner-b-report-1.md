# lint-owner-b report 1 (S11 session 1): the admission and its proofs; the bounded battery, 2026-12-22 01:15Z

## Outcome

- **The lint admits the guarded disjointness term; 0 refused on a1/vpr and a1/st; the 28 refusals are gone** [R]. Audit LA can
  start. No decision blocks it.
- **Read-chain mutants: all refused, by `lint_cell_place_chains`** [R]: 608/608 (bounded set), 718/718 (the stopped full
  battery's rows); none clean, every one with the rule's "record 0065 item 19a" message.
- **Silicon runs: NOT run.** This hand-back ends my run, so resume me (or give the list to a fresh agent):
  `lint-owner-b/run_list.sh` (21 mutants + 3 unmutated twins, one run at a time through `lint-owner/run_one.sh`).

## 1. The admission

`scripts/lint_viper.py`: `range_atom_guards`, `guarded_disjointness_problem`, `LOOP_BLOCK_EQUALITY_RE`, called from
`loop_place_guard_problem` (part of `loop_place_conjunct_problem`, a **G** rule: the loop invariants are assumed). Admitted:
`!(G && block_of(X) == block_of(B))`, X a `Ref` formal, B the place's own variable (not X), G exactly the text of a guard under
which the method's `requires` states a range atom over X (scalar, structure-leaf or indexed-leaf row). It only strengthens
the guard of the place's invariants (their antecedent); Silicon proves the invariant before it assumes it (in the docstring).
The base emission was not re-emitted by hand: the 28 refused lines are the range atom's own guard inside the range test [R];
probes emitted with `frozen/base` (no Silicon) are refused by the base lint the same way (7 lines each), so it is base text.

Tests: `LoopGuardedTermTests` (9) in `scripts/test_lint_viper.py`; fixtures
`scripts/testdata/s11/{range_maybe_null,guarded_two,guarded_leaf,guarded_index}.vpr{,.map}`. With the rule switched off or
weakened they give 18 to 24 failures [R].

## 2. Proofs [R] (`lint-owner-b/proofs/`)

| corpus | new lint | base |
|---|---|---|
| base/vpr | 12696 files clean | clean (edg-backend's `base/vpr-lint.log`) |
| base/st | 4802 files; the one line is "no MANIFEST" (directory mode) | clean (`base/st-lint.log`) |
| a1/st | 4826 files; the one line is "no MANIFEST" | clean (`a1/st-lint.log`) |
| a1/vpr, 12620 files | byte-identical (`.vpr` and `.map`) to base/vpr files, so clean | same |
| a1/vpr, the other 148 | **148 files clean** | **28 problems, 4 files** (`heap_array_loop_range_maybe_null{,_wrong}.c`, both modes) |

So the only verdicts that change are those 4. a1/vpr was proved by identity plus the 148; I stopped my whole-directory run of it.

- `test_lint_viper.py` 2571 OK; `test_lint_mutate.py` 103 OK; `test_viper_tokens.py` 121 OK (1 skipped); `format.sh --check` 141
  conform. After the 2571 run I re-flowed one docstring; the two new classes rerun on the final text (20 OK).
- sha256 `lint_viper.py` f698c2048eab1b03..., `test_lint_viper.py` 2f3733c3f74ee3e1...

## 3. Battery

- **Full run, stopped** (its process groups killed): 202 inputs, **14936 mutants** (15138 files); 4786 rows (63 inputs
  complete) after about 62 minutes, about 80 a minute; about two more hours would have been needed. My miss: I gave no
  interim figure.
- **Bounded run** (your bound; `bounded.py`, `battery/bounded.{log,tsv}`): **680 mutants linted** = 608 read-chain (every one of
  6 programs, both modes: heap_array_fill_sum (doc), heap_array_fill_read, heap_char_borrow_range,
  heap_char_loop_local_array, merge_sort_array, heap_array_loop_cell_array_and_member) + 72 sampled (at most 3 per (class, line
  kind), twins first, Part A's lines only, over the new cell tests and changed self-test cases); 338 of the 680 verdicts were
  reused from the full run (same rules). **Left out: 14256 of 14936.** The 12 unmutated inputs have 0 problems.

| class | line kinds: lint verdict |
|---|---|
| frame-, value-, flag- drop/flip; drop-tk, flip-tk, other-tk on framing / value-arm / flag-arm | all refused |
| drop-tk, flip-tk, other-tk, out-of-guard on invariant, assert, ending-row | all clean |
| no-null-test, wrong-root, own-root on invariant, assert, ending-row | all clean |
| no-null-test, wrong-root, own-root on `if` lines | refused (3 each), the older whole-block place rules |

## 4. The Silicon list (`battery/runs.tsv`): 21 = the clean (class, line kind) pairs, each from a must-fail twin

| classes (each on assert, ending-row, invariant) | twin (c++20) | expected error |
|---|---|---|
| drop-tk, flip-tk, out-of-guard | cell_array_member_wrong | check L31 |
| other-tk | cell_array_and_member_wrong | check L37 |
| no-null-test, wrong-root, own-root: assert | cell_array_and_member_wrong | check L37 |
| no-null-test, wrong-root, own-root: ending-row, invariant | cell_written_site_wrong | check L34 |

**Predicted for all 21: not verified** (the twin's error stays, possibly with others) [I]: an `invariant` mutant changes what is
proved at entry before it is assumed; an `assert` or ending row only checks. Limit of the sample: these three twins are the
shortest; in a twin where the function holds no block token (cell_callee_wrong), widening or narrowing `!tk` acts
differently, and that shape is not in the list.

## Deviations and findings

1. **"G missing" is a narrow tightening** of the older disjointness rule: the bare `!(block_of(X) == block_of(B))` is refused
   only where X is a formal whose every range atom in the `requires` has a guard. Everywhere else it stays admitted (also the
   `!=` spelling over such an X: not the form `heap_arr_range_hit` writes; it too only strengthens the guard). No corpus verdict
   moves. To drop it: remove the `len(parts) == 1` branch and two asserts.
2. **A form left refused, outside "X a pointer formal"** [R, `lint-owner-b/probe/g_part.c`]: a guarded range over a structure's
   array member (`s == NULL || cerastes_owns(s->v)`) beside a `malloc`'d `int` block in a loop: the lowering writes X = a bound
   local (`t__2`), and both lints refuse it. Lint only (`check.sh`), no corpus program has it; not run with Silicon. Default:
   leave it, a line in `notes`; admitting it needs G read from the `requires` over `loc(member(R,i),j)`.

## Next

Silicon list on resume; then Part B's admission (`carried_term_family`) on S/frozen/b1. Audit LA's diff:
`scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/testdata/s11/` (`scripts/check.sh` in `git status` is not mine).
No process of mine is running (the java/z3 on the machine are others').

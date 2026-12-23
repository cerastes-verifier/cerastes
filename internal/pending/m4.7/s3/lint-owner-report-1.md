# lint-owner report 1 (M4.7 session 3, Part B: the lint's clause rule for contract types)

## Outcome
The comment switch is gone: every unmarked clause of every function type is read, and the comment `C/C++ contract type` admits
nothing by itself. The lowering writes the mark now (il-analyst), and **everything emitted lints clean**: the whole self-test
(4869 files), the Part B programs of `part-b-tests/` (94 files, every one a contract type) and the tree's function-pointer and
`static_local_ext` tests with the two doc examples (798 files). Two refusals of valid dispatchers were found and closed (rules 8
and 9). Lint and mark belong in one commit (Commit 4); Commit 3 landed without the files below.

## The mark (closed) [R]
` // cerastes:type-clause` at the end of every `requires` / `ensures` line a typedef's clause gives, on both methods. The three
`contract_*` fixtures re-emitted from `cerastes-vir-selftest` are byte for byte what my script had marked by hand, maps included.
`fnptr_two_types.vpr` had the same mark lines; its older text differed in two `__wf` comments and the map messages (the type's
name where the fixture said `fnptr_ext_1`): the emitter is right, the fixture was stale, and it is re-emitted.

## The rules [R: scripts/lint_viper.py, `lint_fnptr`, `lint_fnptr_contract`, `lint_fnptr_body`]
1. The mark stands only as the whole comment of a clause line in the head of one of a type's two methods, never on `fp != NULL`.
   Any other occurrence of `cerastes:type-clause` in the file is refused.
2. A marked clause and `C/C++ contract type` above BOTH methods go together (either alone is refused; one method alone saying it is
   refused); that comment's type is the trusted reason's and its role is the method's.
3. The trusted method's clauses equal the dispatcher's without `fp != NULL`, clause for clause AND mark for mark. The texts are now
   compared with their grouping (canonical form), not `norm_viper`, which drops it: a regrouped `ensures` on one side passed before.
4. Every unmarked clause of either kind of type is judged by the plain type's reader (ranges, WF, block and amount facts, static
   atoms). A contract type may add the one bound of a `Perm` result, `(none < out_n) && (out_n <= write)` (record 0052 item 5).
5. A marked clause says nothing of a `static` local (address tests and leaf reads of cover guards aside).
6. Header lines hold `requires` / `ensures` / `decreases` alone, for contract types too (before, a continuation line on a contract
   type was read by nothing).
7. Methods without a body: the rules that are generic over them (ghost amount and amount-result bounds, grouping forms, `static`
   atoms, read-only and string rows, instances) have no name gate that skips `fnptr_ext_<k>`, so they judge marked clauses.
8. **A change outside the clause rule:** inside a dispatcher, `if (!(C)) { assert false }` (no `else`) is now accepted beside the
   empty case split. The lowering writes it for an output amount (`ensures(r, reads(*r))`), and the old rule would have refused
   such a contract type. Now confirmed on emitted dispatchers [R]: 12 of the 94 Part B files hold it, and the base lint refuses
   `fnptr_ct_static_handed` at those two lines (`lint-owner/one/`).
9. **Outside the clause rule too:** an argument may go through a temporary (`passed_through`; a range parameter: `t__0 := v_a__0`,
   the rows and lent amount over `t__0`, the call on `t__0`; edg-backend-b's report 2). Accepted only where the statement stands in
   the call's own path, gives a `t__N` the value of one of the dispatcher's formals, is that temporary's ONE assignment (a call's
   several targets now count as assignments, which also closes it for the formals' locals), and every mention of the temporary is
   between it and the end of the path. The argument's place is judged as before. `w_p1`, `w_sh`, `w_k1` lint clean.

## What the rules cannot see (stated in the module docstring)
- A marked clause the typedef does not write, on both methods alike (the text holds no C source). `check.cpp` and the tests are the guard.
- A contract type with NO implementer in the unit: any integer range on its unmarked range lines, because the type's name is the typedef
  (the plain types' limit for enum, typedef and struct names, now every integer position). The signature in the comment would close it;
  I did not ask for it (it would trust the comment again).
- Rule P (0037 item 12, 662/663) and the partnerless allow-list (0052 item 2a) have NO lint rule for declared-only functions either
  [R: no match for 662/663 in the lint; 2a only in prose]; they are the encoder's. So nothing to carry over: the Part B reader must apply
  them and pins must hold them. Cover guards (0055) are not judged, as before.

## Tests
- `test_lint_viper.py`: the two old tests of the switch replaced by new ones in `FnptrMethodTests` (with the temporaries' must-pass
  and 15 must-fail forms: another argument, assigned twice, assigned again between, a call's target, another path, after the call ...)
  and a new class `FnptrContractEmittedTests` on emitted text. Each condition of the clause rule (14) and of the temporary rule (6)
  removed alone makes a test fail (`lint-owner/ablate.py`; the unchanged copy passes).
- `lint_mutate.py`: new classes `fnptr-contract-differs` (a clause dropped from or changed in one method, `ensures false` added to
  the trusted one, `fp != NULL` moved, an implicit atom twice) and `fnptr-type-clause` (the marks and the comment);
  `fnptr-contract-stronger` now covers contract types (unmarked lines only) and its inserted rows carry a map entry, so they are
  refused by the rule, not for the missing entry. Over the fixtures the only clean mutants are `fnptr-branch-dropped` (limit LR1).
- Fixtures [R], `scripts/testdata/q76_fnptr/`: 8 untracked files to add (`.vpr` and `.map` of `contract_int`, `contract_old`,
  `contract_no_implementer` and **the new `contract_range`**, a C program with a range parameter, `lint-owner/range/contract_range.c`)
  and 2 changed (`fnptr_two_types.vpr` and `.map`). `contract_range` is two files more than the set you counted.

## Proofs [R] (all `CERASTES_JOBS=1`, `nice -n 19`; logs in `lint-owner/`; no Silicon run by me)
| Run | Result |
|---|---|
| `test_lint_viper.py`, whole (lint and tests as of 10:53 local, before rule 9 and the re-emitted fixtures) | 2636 ran, OK |
| after the last edit: its function-pointer classes (`-k Fnptr`, then `-k FnptrContract` after `contract_range` was added) | 65 OK, 7 OK |
| `test_lint_mutate.py`, whole (final files) | 112 OK |
| `test_viper_tokens.py` | 121 OK, 1 skipped: the corpus test (no `CERASTES_TOKEN_CORPUS`; no code token is added) |
| lint over the whole self-test output, marks emitted (lint before rule 9) | 4869 files, no problem but the missing MANIFEST |
| its 32 files with a function type or a mark, final lint; the one file a later binary changed | clean |
| lint over the Part B programs, regenerated (`-j 2`, copy of `build/cerastes`, no-Silicon hook) | 94 files clean, 0 missing |
| lint over the tree's function-pointer and `static_local_ext` tests and the two doc examples, regenerated | 798 files clean, 0 missing |
| `w_p1`, `w_sh`, `w_k1` (edg-backend-b) | clean (p1 and sh: 2 problems each before rule 9) |

No file the old lint accepted is refused: nothing emitted is refused at all. `check.sh` and `run_tests.py` on tests: not run.

## Files (all under scripts/; Commit 4)
`lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `testdata/q76_fnptr/` (above).

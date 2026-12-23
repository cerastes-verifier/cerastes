# lint-owner-b report 1 (M4.7 session 3): the dispatcher's result (Audit B, S1 and N3)

## Outcome
S1 and N3 are closed in the lint. Nothing emitted is newly refused, the auditor's mutants are refused, and the three suites pass on the final files. No encoder change, no
existing expect line or golden touched, no commit made.

One item for you: auto mode denied a `kill` of my own test chain (I had wanted to restart it after a docstring edit). I did not work around it: the chain ran to its end and I reran
on the final files. No process of mine is left (see "Processes").

## The rule [R: scripts/lint_viper.py, `lint_fnptr_body`, `path_results`]
What is emitted (read on a C program with `bool`, enum, pointer, structure, `void` results, and on the self-test's amount dispatchers) [R]: a call never writes a result itself; each
path does `t__A, t__B := callee(...)` and then `res<leaf> := t__A`, with no conversion for any kind; `void` has no result; an output amount `out_<n>` is computed by the
dispatcher and the call's `Perm` targets are used nowhere.
The lint now requires, on each path (every branch and the tail):
1. the call gives each of the callee's results to a `t__N` of its own, assigned by nothing else; the callee's results other than amounts are the dispatcher's, by name and order;
2. each result of the dispatcher is assigned once, after the call and before the path's jump;
3. a result that is no `Perm` is assigned exactly the call's temporary of that result; a result is assigned nowhere else;
4. the temporary of an amount the callee gives back stands in the call alone.
N3: a `var` line is `var <name>: <Int|Ref|Bool|Perm>` and nothing more, the name declared once (formals and results count as declared).
Stricter than the briefing: a direct `res := f(...)` is refused, since the lowering never writes it (positive identification).

## What it does not see (now in the module docstring)
- The value of an output amount (the exhale of the dispatcher's `ensures` holds it), and what an `assert` says (it only adds an obligation).
- (d) A marked clause the typedef did not write is caught by nothing after the reader (`read_type_contract`): the lint trusts the mark, and `check.cpp` only compares the two methods
  with each other. A clause of the type that both methods lack is not seen either. My first wording ("check.cpp's" job) was wrong and is corrected; so is the older "`check.cpp`
  compares the two clause lists, and the tests are the guard".
- The rules read one statement a line, which the token check holds (record 0067 item 17 (f)). Probed: with the token check off, `assert P res := 1` lints clean; with it on (the real
  commands) it is refused [R].

## Proofs [R] (all `CERASTES_JOBS=1`, `nice -n 19`; logs in `lint-owner-b/`; no Silicon run)
Final hashes: `lint-owner-b/final.sha`.
| Run (final files) | Result |
|---|---|
| `test_lint_viper.py`, whole, as 3 shards of the discovered order (`shard.py`; one serial run takes about an hour) | 881 + 881 + 880 = 2642 of 2642, OK |
| `test_lint_mutate.py`, whole | 113 OK |
| `test_viper_tokens.py`, whole, WITH the corpus test, `CERASTES_TOKEN_CORPUS`=self-test:tree:Part B (798 + 94 + 4869 files) | 121 OK, 0 skipped |
| lint, self-test output | 4869 files clean |
| lint, every fnptr_* / static_local_ext_* / function_type test, regenerated afresh at 18:36 (`fnfinal/`, 810 expected, 0 missing; holds the split) | 810 files clean |
| lint, Part B programs, regenerated | 94 files clean |
| lint, `test-mutator-c/split-vpr/` and `vpr-added/` | 12 and 4 files clean |
| lint, `audit-b/res/` r0, r1 to r5 | r0 (resk's real emission) clean; r1 to r5 refused at line 45 |
| lint, `audit-b/mut/` m13, m14 | both refused (the `var` rule); m0 clean |
| lint, the other `audit-b/mut/` | m1 to m12 refused; m15 is byte-identical to m0 (the mutation never applied), so its "clean" says nothing |
| new class `fnptr-result-replaced` over every dispatcher of the three corpora (312 files, one mode per tree file; `mutall.py`) | 2605 mutants, 0 clean |
| each new lint condition removed alone, `-k Fnptr` (`ablate.py`) | each makes a test fail |
The corpus test read the tree set of 17:22 (798 files, before the split) with the self-test and Part B. The Part B lint (94 files) and the class sweep ran before the docstring edit
of (d), the only difference from the final lint; all other lint rows are the final file. A regeneration of every test (13,508 files, `full/`) did not finish: its 1800 s limit ended
it (exit 124) at 18:36, so I count nothing from it. `check.sh`'s corpus step reads that whole set, so the table's full check is still `check.sh`'s to run; this change adds no token.

## Tests added
- `test_lint_viper.py`: `FnptrMethodTests` (result: a constant, +1, another path's temporary, dropped, doubled, before the call, after the jump, in the prologue, in an `if`, from the
  call itself, target no temporary / assigned again / two / callee of other results; the `var` forms), `FnptrEmittedTests` (each result kind and leaf; the output amount).
- `lint_mutate.py`: class `fnptr-result-replaced` (constant, temporary + 1, another path's temporary, dropped, twice; an amount: dropped, twice); its test in `test_lint_mutate.py`.
- New fixtures to add, `scripts/testdata/q76_fnptr/`: `fnptr_result_kinds.vpr(.map)`, `contract_amount.vpr(.map)` (besides your predecessor's 8 untracked and 2 changed).

## Processes
None of mine is left (`ps`, 18:40). The full regeneration stopped at its own limit; no process of it remained.

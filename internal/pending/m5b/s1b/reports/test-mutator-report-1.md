# test-mutator, report 1 (M5b s1b, question 1010)

## Outcome

- 8 new tests, all pass on the new build: `run_tests.py -j 4` over them gave 35 passed, 0 failed (native-ok with clang and GCC included).
  `--check-headers` is green (11347 headers).
- The 4 new must-fail `rejected` files are all reported **verified** by S16's build (no fix), in every mode.
- The table (166 front-end programs on both builds): the only differences are in the leading `requires`, `ensures` and `decreases`.
  No difference in any other attribute. No program is refused by S16 and accepted by the new build. Of the 34 accepted by both,
  none differs in the walk listing.
- Nothing was committed or staged, and no existing test was touched.

## New tests (paths from the worktree root)

No existing test held any of these forms.

| File | Modes | Expects | New build | S16 build |
|---|---|---|---|---|
| `tests/memory/contract_each_declarator.c` | c23, c++20 | verified | verified | not run |
| `tests/memory/negative/contract_each_declarator_requires.c` | c23, c++20 | `precondition @ L19` (the call of `bb`) | as expected | not run |
| `tests/memory/contract_each_declarator.cpp` (`cerastes::owns`, `::g`; macros, so native-ok) | c++20 | verified | verified | not run |
| `tests/memory/negative/contract_each_declarator_requires.cpp` | c++20 | `precondition @ L18` | as expected | not run |
| `tests/annotations/negative/prefix_contract_later_declarator.c` (`h1.c`) | c23, c++20 | `contract_not_after_parameters @ L15` twice | as expected | **verified**, both modes |
| `tests/annotations/negative/prefix_contract_later_declarator.cpp` (`h1.cpp`, `[[cerastes::...]]`) | c++20 | the same, `@ L13` twice | as expected | **verified** |
| `tests/annotations/negative/prefix_contract_later_declarator_third.c` | c23, c++20 | the same, `@ L16` twice | as expected | **verified**, both modes |
| `tests/annotations/negative/prefix_contract_later_declarator_decreases.c` | c23, c++20 | the same, `@ L11` once | as expected | **verified**, both modes |

The `precondition` twins have `bb` requiring `g > 1` and `aa` `g > 0`, so they fail only if `bb` has its own `requires`.

## The three extra forms

- **Three declarators.** The plain form (only `aa` declared before) gives 2 errors on the new build, not 4: EDG reports each leading
  attribute once per source position. So it cannot tell whether the third declarator got the contract. The test therefore declares `aa`
  and `bb` before, so both errors come from `cc` alone. A fix that restored the list only for the second declarator would fail it.
- **The second function declared before, not the first: no difference, no test.** Both builds give the same two errors, on `aa`:

      void bb(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
      CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void);

- **`decreases` in front.** It differs: S16 verifies the non-recursive form (the test). A recursive `bb() { bb(); }` was not a false
  verification on S16: it refused it with `missing_decreases`, where the new build says `contract_not_after_parameters`.
- A block-scope declaration with a leading contract is refused with #1835 on both builds (probed, no test).

## The table's differences

Full table: `build/m5b/s1b/leading-table.md`. C23 and C++20 give the same cells. Line 1 declares `f`, line 2 is the declaration of two.
"walk g" is what `--cerastes_walk` lists on `g`.

1. `int f(int) [[cerastes::requires(1)]];` + `[[cerastes::requires(1)]] int f(int), g(int);`
   S16 accepted, walk g none. New: L2 `contract_not_after_parameters`, walk g `requires`.
2. `int f(int) [[cerastes::ensures(1)]];` + `[[cerastes::ensures(1)]] int f(int), g(int);`
   S16 accepted, walk g none. New: L2 refused, walk g `ensures`.
3. `int f(int) [[cerastes::decreases(1)]];` + `[[cerastes::decreases(1)]] int f(int), g(int);`
   S16 accepted, walk g none. New: L2 refused, walk g `decreases`.
4. `[[cerastes::requires(1)]] int f(int);` + `[[cerastes::requires(1)]] int f(int), g(int);`
   S16: error at L1 only, walk g none. New: errors at L1 and L2, walk g `requires`.
5. The same with `ensures(1)`: S16 L1 only; new L1 and L2.
6. The same with `decreases(1)`: S16 L1 only; new L1 and L2.

Lines 4 to 6 are refused by both builds; only the second diagnostic is new.

## Not run

- The full suite, `scripts/check.sh`, `test_run_tests.py` (no harness change), `lint_viper.py`, mutation runs.
- The positives and their twins on S16's build.
- In the table: class members, friends, templates, namespaces, `g` (rather than `f`) declared before, several attributes in front at once
  (the `requires` + `ensures` pair is covered by the tests only).

## For the orchestrator

`git status` in the worktree now shows `third_party/edg` staged (`M `) and `CLAUDE.md`, `internal/notes/m5b.md`, `internal/questions.md`
modified. None of that is mine; please check the staging before the next commit.

Probe scripts and outputs: `/tmp/claude-1000/s/398352668150/scratchpad/tm/` (`table.py`, `md.py`, `results.pkl`).

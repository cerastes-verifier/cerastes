# il-analyst-l-b, report 1: question 1421 (b), the node opened again before the rows of a `return`

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2`, `A` = `S/il-analyst-l-b`. Side tree `S/il-analyst-l-b-wt` (cac04e8c37 + my change).

## Outcome
Built as record 0071 item 6's last bullet says, with counsel's changes. No existing expectation changes but the pin's. No must-fail test came to verify but the pin. No counsel call of my own. Nothing written in `W/src`.

## Patch
`A/q1421-after-part-f.patch` (dry run on W's files now: applies; `lower.cpp` hunk 2 at +61 lines). `git apply` or `patch -p1`, then `git add -N src/viper/selftest_cases104.inc`. (`A/q1421-side.patch` is the same against cac04e8c37.)
- `src/vir/lower.cpp`: `guarded_unfold` (the tail of `inserted_unfold`, shared); in `block_returns`, after `if (rs.empty()) return;`, a loop over the sites: `list_predicate_of(block_ptr_type(s))` null = no node, no line; a node site with a guard (`r.g`), a `via`, a `path`, or not on `Formal`/`Result` = `internal_error`; else the block over `r.ptr`.
- `src/viper/selftest_cases104.inc` (22 cases), `selftest.cpp` (include behind 103, `define_s1421_cases()` behind `define_s14f_cases()`).
- `scripts/format.sh --check` in the side tree: 166 files conform.

## Floors (check.sh)
+22 lowering cases, +0 rejections. On cac04e8c37 alone 5389 / 1684. In a joint build with Part F as it stood at 10:13 (stash tree): **5399 / 1689**, 0 problems, my 44 files byte-identical to the side tree's. Part F may still move these.

## Proof 1: Viper
`regen_vpr.py`, final binary: 16516 files written, 0 missing. `S/tools/unopen.py` (mine; removes exactly the blocks, checks the one `unfold.failed internal` map row of each, shifts later rows and the `// expect` lines of self-test files, demands base byte for byte):
- tests: 16516 compared, 140 `.vpr` changed (**70 tests: 23 verified, 47 error**, all under `tests/memory/` but `doc/.../tutorial/trees_folders.c`; none in `tests/long/`), 172 blocks, **0 problems**. Lists: `A/changed.all`, `A/changed.error` (with headers), `A/changed.verified`.
- self-test: 5367 common files, 4 changed (`partp_block_site_over_a_node_without_a_payload_is_accepted`, `s13f_return_second_node_fails`, `s13f_site_new_node_verifies`, `s13f_site_second_node_fails`), 4 blocks, 0 problems; all 4 pass in Silicon.

## Proof 2: Silicon
- **All 47 changed must-fail tests**, both modes, `run_tests.py` (category and line as a multiset): 100 runs pass, 2 fail = `own_walk_limit_block_site_contract.c` in c23 and c++20, "expected errors, but the program verified". The pin only (`A/run.error.log`).
- Output of each of the 47 in one mode, base against new binary: byte-identical (messages and notes too) but the pin (`A/pairs/`).
- All 23 changed positives (fewer than 30), one mode, base and new back to back: verified on both; total 339.2 s base, 341.0 s new, under load 25 to 40. The four that looked slower, run twice more: 100.6 s base, 96.4 s new. No slowdown seen.

## New self-test cases
22/22 pass in Silicon. 11 positives, list and tree, parameter and result, reassigned parameter, `return` mid-body and in a loop (landing), two sites, after a call, after a kept walk, `return` in a kept walk, a site over no node; **each positive with a block fails when the blocks are removed** (11 of 11, `A/strip.run.log`). 11 must-fail: handed away, node freed, parameter reassigned and list dropped, empty list, two sites `q == h->next` in both orders for list, tree, mutual pair.
- The two-site order is real: with `h` first the separation row of the leaf against `q` fails ("promises the list `h->next` owns on return, but it may share a block..."); with `q` first `q`'s own rows fail.

## Vacuity (counsel's audit attack)
`assert false` behind every exchange of 11 programs (reverse, the two-site ones, result, loop landing, kept walk): 17 of 17 fail at that assertion (`A/vac.out/`).

## C drafts for you: `A/tests/memory/` (12) and `A/tests/memory/negative/` (9)
All 21 pass `run_tests.py` in both modes with native-ok (94 runs, `A/drafts.run.log`). Headers say they are NOT pre-registered.
- `own_walk_block_site_contract.c` is the pin moved out of `negative/` (now verified). Also edit: the `twin:` line of `own_walk_block_site_contract_unfold.c` names the pin, and the `twin-exempt` text of `_list.c` names it.
- Two-site programs use `requires(... h->next == q ...)` and `CERASTES_FOLD(cerastes_owns_block(h))`. A call in place of the fold loses `h->next == q`, so it does not reach the case.

## Findings you should know
1. **"An empty list where the `ensures` says `h != NULL`" cannot be written over a parameter**: the reader refuses an instance in `requires` beside a site in `ensures` ("an atom ... beside an instance of a predicate in one contract"). The draft asks it of the result (`own_block_site_result_may_be_empty.c`). For the same reason the self-test programs ask for the node in `requires` and close it by `fold`, a call, a loop or a walk.
2. **A diagnostic changes where the program still fails.** `requires` node `h` and `h->next == q`, `ensures` both, empty body (`h` open at the return): base says "returns without owning the whole allocation `q` points to", new says "promises the list `h->next` owns on return, but it may share a block...". Same category and line. No existing test.
3. **One redundant error can disappear** (`A/alias/compared.c`): drop `h`'s list, make a new one `r`, `if (r != h) abort();`, `ensures` the site over `h`. Base: `lifetime`, `pointer-comparison`, `permission`. New: the first two; on the path `r == h` the exchange opens `r`'s node and `h`'s rows pass. The program is still rejected for the comparison with the dead pointer. `undecided.c` (no comparison) and `freed.c` still fail `permission`. For the audit.
4. The reader refuses every other node site probed (guarded by `?:` and `||`, through a load, a global, under `old`, on `h->next`, `s->head`), all exit 2, so the `internal_error` is not reachable from C by those (`A/guard/`).
5. Block text for the lint-owner: `S/part-e-rows.md`.

## The 10:13:36 stash
Reported at once by SendMessage; you restored it. I touched nothing in W. A joint tree I built from the stash commit is removed (`git worktree remove`).

## Left on disk
`S/il-analyst-l-b-wt` (with its build and untracked copies of the drafts) and `A/`. No process of mine runs.

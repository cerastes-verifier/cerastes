# lint-owner, report 1 (S15 session 1): `lint_freezes`

## Read first
The orchestrator's last message changes the freeze of an array leaf (a proved `fz_arr_T(r, N)` call for the two quantified
`exhale`s). **This report is of the version BEFORE that change; none of it is built.** My context is far past 350k tokens, so
I hand back now; `lint-owner-state.md` says what a fresh instance does.

## Outcome
`lint_freezes` (record 0078 items 2 and 13 as filed, `d3d55511bf`) is in `scripts/lint_viper.py` and accepts what the lowering
in the tree emits; 13 `freeze-*` mutation classes in `scripts/lint_mutate.py` are all killed on emitted text; programs
without a freeze are judged as before (results below). No decision is open. It is not to be committed as it is: the array change above
comes first, and my changes are unreviewed (Audit LL).

## What the rules accept (positive identification) [R: scripts/lint_viper.py, the block "Frozen `const` locals"]
- **An `exhale` with an amount below `write`** is only a freeze or part of a frozen local's scope exit; anything else is refused.
- **A freeze** (`write / 2` only): `exhale`s over one local X that the method allocates on exactly one `X := alloc_..(..)` line:
  one statement per cell `exhale acc(R.v_T, write / 2) && acc(R.d_T, write / 2)` (R = X or a `loc(member(..),0)` chain over X), one
  `exhale forall` per field of an array leaf; the set equals the cells of the allocation (read from the trusted `alloc_*`
  `ensures`), never the liveness cell; in the allocation's block (an edge freeze may be nested in it); directly behind
  `assert`s of category `internal` (`assert.failed`, the marked reason on quantified rows only) that state every one of those
  cells held whole. A freeze names no `t__` temporary (its own are `fz__<k>`).
- **Once on each path:** the last freeze of X in text is the declaration's; each earlier one stands directly before a
  `goto l_brk__<n>` that passes it (above it, its label below it in the block, no exit of X before the jump), and every such
  jump has one; none behind. A freeze standing directly before such a jump with a write of X below it is refused.
- **Exits of a frozen local:** exactly the allocation's cells and the liveness cell; cells at `write / 2` when the point (the
  `goto`'s line for a landing, else the exit's own) is behind the declaration's freeze in its block, else `write`; the liveness
  whole; the `assert`s before state the same amounts for every cell; an array leaf's half exit also has
  `perm(loc(block_of(..), 0).v_T) == write / 2` (`internal`) behind its marked rows. An exit names no `fz__`.
- **An exit of an unfrozen local** with an amount or a row at `write / 2`: refused.
- **Loop rows** over the whole of X's array (invariants; entry and back-edge `assert`s by their map messages): `write / 2`
  behind the freeze, no amount before it, never another constant amount. A snapshot (`Perm` local) amount is the older rules'.
- **Behind a freeze:** a field store into X needs a row `perm(R.v_T) != write` above it; a `zero_arr_*` into X is refused.
- Accepted lines are rewritten without their amounts, and the freeze's lines, its `internal` rows and the exact rows are
  blanked, so the older rules read the shapes they read before. The freeze's `internal` rows' marked map entries are exempted
  from `lint_quantified_rows` (the one other change: `| freezes.rows` in its two calls). A method with no `write /` and no
  `exhale` with an amount is not read.

## Differences from the briefing, for your ruling
1. A store behind the freeze is **not refused outright**: record item 2 keeps a store through the address as a `permission`
   failure and Part C's twins emit it. `copy_arr_*` is left to `lint_array_copy_calls` (which demands the destination rows).
2. Loop entry and back-edge rows are told from a call's rows by their map message.
3. `FZ_TEMP_RE` reads `t__` and `fz__`: not "`fz__` only", because a structure's **exit** binds its array member to a `t__`
   (as any structure's exit does) and the store rule follows the initializer's `t__`. The two are kept apart where it
   matters: a freeze that names a `t__`, and an exit that names a `fz__`, are refused. [R: 480 accepted freezes of the emitted
   texts name `fz__` 104 times and `t__` never.]
- `part-l-rows.md` section 1 still says "NO temporary is added" and prints `block_of(loc(member(..)))` rows: out of date.

## Admission for internal/notes/s9.md
**`lint_freezes` (record 0078):** the lint cannot derive from the Viper text which locals are `const` objects: a `const`
object left whole (no freeze, exits at `write`) passes, and so does a freeze of a local that is not `const` (which then fails
closed at its next store). That the freeze stands behind the whole initialization is read only as "behind `internal` rows in
the block of the allocation": a freeze above the last initializer store passes and fails in Silicon at that store. Which jump
a landing belongs to is read from the landing labels (record 0038 item 9a). `viper_mutate.py` on the must-fail twins and the
must-verify positives are the check.

## Fixtures and tests
`scripts/testdata/freezes/` is now all emitted text (map paths replaced by `t.c`): nine `emitted_*` (the self-test's `cof_*`)
and three programs from C through `build/cerastes` with the no-Silicon hook (`scalar_array` = the planning's `cl.c`;
`struct_param` = a `const` parameter and structure with loops and `return`s; `switch_array` = a `const` array in a `switch`
body), which the targeted refusals edit. Sources of the three: `build/s15/s1/lint-owner/t2/`. `TestFrozenLocals`
(34, scripts/test_lint_viper.py), `TestFreezeClasses` (2, scripts/test_lint_mutate.py).

## Results (2026-12-25)
- **Corpus against the base lint** (the final lint; `scripts/lintcmp.py`, base = `25b1b3e113`): `build/s15/s1/base/vpr`,
  16516 files: 0 problem lines under both, no difference. The current VIR self-test's 5414 files: the new lint reports
  nothing; the base lint's 120 lines on 23 `cof_*` files are gone; no file newly refused.
- **Programs from C with a frozen local** (`scripts/regen_vpr.py` with a copy of `build/cerastes` of 16:02Z; 75 test files, the
  `const_obj_*` tests, table T-L's 16 and the flips): 137 `.vpr` written, all lint clean; 133 hold a freeze. Not written (the
  front end rejects them in C++ mode, so nothing to lint): `const_obj_local_copy.c`, `const_obj_local_copy_wrong.c`,
  `doc/modules/ROOT/examples/memory/const_objects.c`, each `[c++20]` only (**test-mutator's: their C++ run does not compile**).
- **Mutants on those 137 files:** 3179, none clean (every class killed; no survivor).
  `lint_mutate` also printed `36 ROWS NOT READ` (its `requires`/`ensures` coverage count, not these classes).
- **Suites:** `test_lint_mutate.py` 169 tests in shards of my own runner: all pass (the one error was my runner's missing
  `__main__` guard; `VerdictTests` passes run directly).
  `test_lint_viper.py`, 3084 tests in 8 shards: one failure,
  `PartESarrGlobalTests.test_the_contract_length_facts_of_a_global_are_the_groups_own...`; it passes alone and **fails the same way
  on the base lint in the same order** (the test leans on module tables an earlier test leaves): not from this change, but it
  is red in any run that orders the tests so. `run_selftests.py` itself: not run.

## counsel calls
None.

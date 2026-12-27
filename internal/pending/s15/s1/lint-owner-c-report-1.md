# lint-owner-c, report 1 (S15 session 1, 2026-12-25)

## Outcome
Done: both late-freeze texts of Audit LL2 are closed ((T) and (Z)), note 5 is fixed, with fixtures, four mutation classes and unit tests. The files are installed in `$W/scripts/` (not committed; they equalled my base copies before the copy). No verifier run (regeneration through the hook only). Not reviewed by anyone: the rules are new code. [R]

Files to commit, sha256 [R] (four of them new and untracked):
- `scripts/lint_viper.py` c1ec70e702bcdbec256a814d7eec89cfb1704fdd4f8da7bc63495081e34e751c
- `scripts/lint_mutate.py` 66cc87b2470a55360ae4cef08f2c3114dcd437d8d487afd1cc034b942757f23e
- `scripts/test_lint_viper.py` 13702835451941729b3e8169b8224f72e0243c4bf6c34dff8680a4ec162beb1f
- `scripts/test_lint_mutate.py` 4e187971f7cde551d942a513274332b402245e1964f17379a7f7183938e97650
- `scripts/testdata/freezes/zero_fill.vpr` 337f0053..., `.map` 0e947afb... (new)
- `scripts/testdata/freezes/cond_address.vpr` 6b468087..., `.map` 453d35f2... (new)
(`scripts/run_tests.py` and `test_run_tests.py` are also modified in the tree: not mine.)

## What the rules accept now [R: lint_viper.py, `_initialization_problem`, between a local's allocation and its freeze]
- (T) a temporary bound to an address of the local: `loc(..)`, bound ONCE in the method, rooted at the local.
- A store whose receiver holds an address of the local must be into one of its cells.
- (Z) per array of the local: one `zero_arr_*` fill at most, of one of its arrays, in front of every store or copy into it; element stores in the order 0, 1, 2, ...; no copy behind a fill.
- Note 5: `_lint_vpr_once` drops the pinned `fz_arr_<t>` declarations themselves, not every declaration of the name (the old lint passed an added `domain fz_arr_int` silently).

## Initializer forms (before (Z)) [R]
Probes in `lint-owner-c/probe/` (strings, partial and empty lists, function-pointer arrays, structures with array members and nested ones, copies, C compound literals, parameters, several declarators, loop and switch bodies, conditional elements; C and C++): all clean under the old and the new lint. By reading `encode.cpp` (`array_initializer`, the structure initializer's loops): fills first, elements in list order, array designators refused. Corpora below: no text refused.

## Evidence on the final files [R]
- `lintcmp --strict-lines`, merged lint before against after: 55,797 files (`base/vpr` 16516, `s14side/vpr` 16812, `merged/vpr` 16972, `merged/st` 5497): 0 newly refused, 0 new lines, 0 gone. `merged/vpr`, `merged/st`, `s14side/vpr`: 0 problem lines. `base/vpr`: 172 problem lines under BOTH lints (pre-merge texts read by the merged lint; not investigated). Log `lint-owner-c/lintcmp.log`.
- Mutants, all 44 freeze classes over 514 texts with a freeze (`merged/vpr`, `merged/st`, `lint-owner-b/regen`, my probes, the fixtures; some texts twice): 31,565 mutants, **0 accepted**. Log `mutlane.log`. (The tool's usual note there, 86 rows not read in 18 files: rows of prelude `function`s, not of methods.)
- The 8 mutants of the four new classes over the two fixtures: all 8 pass the lint before my change and all 8 are refused after, each by its own message.
- Ten copies of the lint with one new check removed each: `TestFrozenLocals` fails on all ten (`removed.py`).
- Both suites whole, one run: `test_lint_viper` 3145/3145, `test_lint_mutate` 178/178, 0 failures (`suites.log`; the scratch tree = merged `scripts/` plus my files). After installing, in `$W`: `TestFrozenLocals` + the two token-check classes 111/111, `TestFreezeClasses` 3/3. `run_selftests.py` over all suites: not run.

## Decisions for you
1. (T) holds for bindings IN FRONT of the declaration's freeze only. Behind it, a temporary bound twice is a legal read through `c ? &a[1] : &b[0]` and stays clean (a unit test pins that).
2. Added beyond the brief, all fail closed, none refuses a corpus text: the receiver rule; a copy behind a fill; a fill that is of none of the local's arrays; the order rule also for arrays without a fill.
3. One assertion of an existing unit test (Commit 1's) changed: `test_a_copy_into_the_local_is_its_one_store` stored element 2 in front of the copy and expected the copy's message; element 2 is now refused at its own store, so it stores element 0 there, and a new line asserts the refusal of element 2. No `expect:` line.

## For `internal/notes/s9.md`: replaces the bullet "A freeze that stands too late"; the paragraph "What stands in front of them" keeps its text
- **A freeze that stands too late** (behind a store that must fail) makes the store verify, in Silicon too; each such text takes a fault of the encoder or the lowering. Between a local's allocation and its freeze the lint refuses what the text shows to be none of an initializer's: a second store into a cell; an element out of turn (an array is written by at most one `zero_arr_*` fill, in front, then element 0, 1, 2 and so on); a second fill, a fill behind a store or a copy, a copy behind a store or a fill; the address handed to a call or kept; a temporary that holds an address of the local and is bound a second time (a conditional address) or is none of its slots; a store whose receiver holds such an address and is none of its cells. **These still pass, and fail open:** a first store into a cell that the initializer does not write (C, an array or a structure without one: `const int a[3];`, its elements in order); the store into exactly the next element of an array (`a[1]` after `const int a[3] = {1};`), and the ones after it in order; the first fill or copy into an array that nothing has written. A store inside a one-line `if`, split over two lines or behind `;` is not counted (the emitter writes none).

(The residuals on declarations without an initializer are probed: `lint-owner-c/residual.py`. The one-line `if` is Audit LL2's note 6, not probed again.)

## Also stale or owed, not my files
- Record 0078 "As built": "two of them are owed before Commit 2" is done once this is committed.
- Audit LL2's two must-fail tests with Commit 2 (a cast's write into a zero-filled element, and one through a `?:` address): tests/, not written by me.

## counsel calls
None. Processes left running: none. I stopped one suite run of my own (restarted with the pinned tools set).

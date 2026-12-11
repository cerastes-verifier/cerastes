# test-mutator (a fresh instance), M4.5f3 session 3: Part E's pins, then Part G's tests

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; it wins over anything older); `tests/README.md`
(the `expect:` grammar, modes, `twin:`, the native check); `internal/pending/m4.5f3/s2/state/test-mutator-state.md`
(your session 2 predecessor's cautions about the harness and the native check).

**Your files:** `tests/` (new files only, unless a task below names an existing one), the harness
(`scripts/run_tests.py`, `scripts/test_run_tests.py`) only if a task needs it (ask first), `scripts/viper_mutate.py`.
**Machine share: 5 verifier runs.** One `run_tests.py` runner in the whole session: **ask the orchestrator before
each run** (say which files and how many). Role name `test-mutator`: reports
`build/m4.5f3/s3/test-mutator-report-<k>.md`, state file `build/m4.5f3/s3/test-mutator-state.md` (start it now).
Scratch: `build/m4.5f3/s3/test-mutator/`.

**Read:** record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`): items 1 to 6 (the sequence
surface you will use in ghost initializers), 13 to 18 closely (ghost code; items 15 and 18 list what Part G owes, each
with a must-fail test), 21; the plan's §1 ("Form built", "Not built") and §5 (Part E and Part G); the header's macros
`CERASTES_GHOST`, `CERASTES_LEMMA` (`include/cerastes.h`, about line 218); `internal/upstream/attribute-registration.md`
§5.15 (what the fork itself refuses in a ghost argument: EDG errors, not cerastes's). Look at existing tests for the
shapes: `tests/annotations/seq_*.c`, `tests/annotations/negative/seq_*.c`, `tests/memory/pred_seq_*.c`,
`tests/memory/verifast/reverse.c`.

## Task 1 (now): Part E's pins (the pin move; Commit 4)

Part E moves EDG to the fork series that parses `[[cerastes::ghost(G)]]` (record 0074 items 13, 14) and registers the
attribute, but **every spec-only entity and statement is refused** with the new tag `ghost` until Parts G and L build
them (a ghost variable at file scope stays refused, home M8). The edg-backend is building that refusal now and will
give the exact message, tag and `expect:` form; write the pins now with `// expect: rejected cerastes-ghost @ L<n>`
pre-registered (correct the form, not the line or the verdict, once the edg-backend reports it; say so in the header),
modes `c23, c++20`, `native-ok` where the native check applies, each with a `// Pins:` line naming record 0074 and the
part that will lift it. Keep them few, one per form, in `tests/annotations/negative/`:
1. a ghost local by the macro (`CERASTES_GHOST(int g = 0);` in a function body) — lifted by Part G;
2. a ghost local by the raw attribute (`[[cerastes::ghost(int g = 0)]];`) — Part G (check how the native check treats
   an unknown scoped attribute; if gcc or clang warn on it under the harness's flags, say so: do not change the
   harness without asking);
3. a ghost assignment to a ghost local (two statements; the refusal at the first, the declaration) — Part G;
4. a lemma (`CERASTES_LEMMA(void l(int x) CERASTES_REQUIRES(x >= 0) { })` at file scope) — Part L;
5. a lemma call statement (`CERASTES_GHOST(l(1));` with the lemma above: the refusal at the lemma's line, the first
   in the file) — Part L;
6. a ghost variable at file scope (`[[cerastes::ghost(int g = 0)]];` at file scope) — stays refused, M8.
Name them `ghost_e_*.c` so that Part G and Part L can find the ones they lift. Do not run them: the orchestrator says
when the frozen build is ready, then ask for the run.

## Task 2 (after Task 1): Part G's tests, drafted under `build/m4.5f3/s3/test-mutator/g/` until the orchestrator says Commit 4 is cut

Part G builds **ghost locals and ghost assignments** (record 0074 items 13 (b), 15, 17, and item 18's sweep). A lemma
call stays refused (Part L). About 40 files: `tests/annotations/ghost_*.c` and `tests/memory/ghost_*.c`, with twins
and pins in each `negative/`, pre-registered from the record before any run (each header says so), modes
`c23, c++20` unless a form is one language's:
- **Verify:** an integer ghost local holding an earlier value, named in a later `check` (e.g. `g = x` then `x` changes
  then a `check` relating them); a sequence ghost local (`cerastes_seq(int)`) built with `_of`/`_concat` and named in a
  `check`; **a prefix sequence kept by a loop** (`CERASTES_GHOST(pre = cerastes_seq_concat(pre,
  cerastes_seq_of(int, a[i])));` each iteration, named in the loop invariant with its length and elements); a ghost
  assignment in a loop that the invariant must state (it is a write of the loop: item 15); item 17: a getter
  application (from `tests/memory/pred_seq_*.c`'s getters) in a `check` and in a ghost initializer over an instance
  held there; the raw attribute and the macro side by side; a ghost local in a nested block, and one per C++ file.
- **Must-fail twins** (one error, one line, one cause each): a `check` on a ghost value that does not hold; a loop
  whose invariant omits the ghost assignment's effect; a ghost initializer whose `_at`/`_take`/`_drop` row fails at
  the statement's line; an element out of `T`'s range in `_of` (conversion); a getter in a ghost initializer over an
  instance not held there (the held row at the statement's line); **a jump past a ghost local's initializer** (a real
  `goto` or `switch` that skips the declaration, then a `check` of its value: refused or a failure, never verified:
  item 15).
- **Pins** (refused, one per form; tag `ghost` unless EDG itself errors first, or `annotation_side_effect`,
  `spec_call_in_code`, `sequence` where those readers own the form: pre-register what record 0074 says and report
  any surprise): a ghost local of a pointer, array, floating, `bool`, enumeration, structure or qualified type, or
  with a storage class; a ghost local with no initializer; an attribute inside the ghost declaration; a ghost
  assignment to a real local, a parameter, memory (`*p = 1`, `a[i] = 1`) or a global; `++g`, `g += 1`, a compound or
  chained assignment; a real call, `malloc`, `++`/`--` of anything, or an assignment inside a ghost initializer; a
  `throw` in a ghost expression (C++); a ghost statement as the unbraced body of an `if`, `else` or loop (EDG or
  `ghost`); ghost code in a `constexpr`/`consteval` function or a lambda (C++; EDG (x) or `ghost`); a lemma call
  (still Part L's: `ghost`, the message names Part L); real code naming a ghost local (EDG: "is spec-only"; one test
  per context that is cheap to write: an expression, `sizeof`, a `case` label in C++ is optional).
- **The native check:** every verify test is `native-ok` (the macros are nothing to another compiler); one harness
  self-test case or test that compiles a ghost file with `-Wpedantic` if none exists yet (ask before touching the
  harness).

Write your list of files with each one's pre-registered expectation into `test-mutator-report-1.md` when Task 1 and
the Task 2 drafts are done, and hand back. Nothing runs until the orchestrator says which build is frozen.

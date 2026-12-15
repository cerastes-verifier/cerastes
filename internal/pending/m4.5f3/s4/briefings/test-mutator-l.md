# test-mutator (a fresh instance, "test-mutator-l"), M4.5f3 session 4: Part L's tests (lemmas, record 0074 items 16 to 18), drafted first

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; they bind you); your Part G predecessors'
state files `internal/pending/m4.5f3/s3/state/test-mutator-g-state.md` and `test-mutator-g6-state.md` and the briefing
`internal/pending/m4.5f3/s3/briefings/test-mutator-eg.md` (how Part G's ~125 tests were drafted, pre-registered,
moved in and run); `tests/README.md` (the header grammar); record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13 to 18 closely; the plan's §1 and §5 ("Part L":
its test list); the Part G tests as models: `tests/annotations/ghost_*.c`, `tests/memory/ghost_*.c` and their
`negative/` twins and pins; `tests/memory/pure_check_unfold_steps.c` (written steps a lemma should replace); S60 (d)'s
fixtures `tests/viper-smoke/memory/s60_d_*.vpr` (the Viper that verified at planning: a recursive lemma over sequences,
one over a predicate, a call per loop iteration, a ghost local assigned in a loop, the termination twins).

**Your files:** new `tests/annotations/lemma_*.c*`, `tests/memory/lemma_*.c*` and their `negative/` twins and pins
(written first as drafts, below). **Machine share now: 0** (drafting only; no `run_tests.py`, no `cerastes verify`).
Reports `build/m4.5f3/s4/test-mutator-l-report-<k>.md`; state `build/m4.5f3/s4/test-mutator-l-state.md`.

**Drafts outside `tests/`:** write every file under `build/m4.5f3/s4/test-mutator-l/drafts/` with its final path
below it (`drafts/tests/memory/lemma_sum_cat.c`, ...), and a mover script `build/m4.5f3/s4/test-mutator-l/mv_l.sh`
(explicit paths). Another agent's proof runs over the whole of `tests/` right now: a new file there would change its
results. The orchestrator says when to move them in.

## What Part L builds (the rule text is record 0074 items 16 to 18; summary)

A **lemma**: `CERASTES_LEMMA(void f(params) contract { body })` at file scope, in no namespace, with a name nothing else
declares; returns `void`; parameters of integer, pointer and `cerastes_seq(T)` types; an ordinary function's contract,
with `CERASTES_DECREASES` when it calls itself; its body all ghost (`if`/`else`, blocks, locals with an initializer
never assigned again, `CERASTES_FOLD`, `CERASTES_UNFOLD`, `CERASTES_CHECK`, calls of itself and of lemmas defined
before it, `return;`). **A lemma call**: `CERASTES_GHOST(f(a_1, ..., a_m));` directly in a block of an ordinary
function's body (loops included), or as a statement of a lemma's body; each argument an annotation expression of the
parameter's type, a pointer argument a pointer variable. The lemma is verified like a function (its `ensures` from its
body; its contract's well-formedness; the leak rows at its end); its call checks the lemma's `requires` at the ghost
statement's line and gives the caller the lemma's `ensures`. Another compiler sees neither (both macros are empty).

## Task 1 (now): draft about 45 files, with a file list

`build/m4.5f3/s4/test-mutator-l/filelist.md`: every file, its pre-registered expectation (outcome, category or tag, the
line), its twin, and the rule it pins. The plan's list, each must-verify with a must-fail twin that fails for one
reason at one line (invariant 2; `mode: c23, c++20` and `native-ok` where the program compiles in both):
- an inductive fact over sequences (`seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)` by recursion on `a`, as S60 (d)'s
  `s60_d_lemmas.vpr`) used by a prefix-form loop, and the twin without the call (the loop's invariant then fails);
- a lemma over a predicate that relates two getters (`unfold`, a local, the recursive call, `fold`);
- a lemma called in each iteration of a loop (a ghost local assigned in the loop and named in its invariant);
- `tests/memory/pure_check_unfold_steps.c`'s written steps as one lemma (a new file; the old one stays);
- a lemma that calls an earlier lemma; a lemma with an `if`/`else` and a `return;`; a lemma with a local of each of
  the three types;
- must-fails: a false `ensures` (`postcondition` at the lemma's `return` or end), a self-recursion with no measure
  (`missing_decreases`, rejected), one whose measure does not descend (`termination` at the call), a precondition
  failing at the call (`precondition` at the ghost statement's line), a dropped instance (`leak` at the lemma's end),
  an instance the caller does not hold;
- one pin per refusal of item 16 (`rejected cerastes-ghost` unless another tag owns it; the edg-backend's reader note,
  coming as `build/m4.5f3/s4/edg-backend-l-report-1.md`, will give each message and tag: pre-register `ghost` now and
  mark the line UNSURE where you guess): a write to memory, to a parameter, to a local; a call of a non-lemma (an
  ordinary function, a `pure` function used as a statement, `malloc`); a loop, `goto`, `switch` in a lemma; a lemma
  call in a `requires`, an `ensures`, a loop invariant, a `check`, as an expression in code; a lemma in a namespace
  (C++), a lemma whose name something else declares (an overload, a prototype); and Audit F's owed list, each its own
  pin: `= delete`, `static`, `inline`, `constexpr`, `consteval`, `_Noreturn` / `[[noreturn]]`, a trailing return type,
  `noexcept`, default arguments, a variadic lemma, a function-try-block, a ghost `main`, an array, reference,
  `volatile` or `auto` parameter or local, a non-`void` lemma, a call of a `_Noreturn` function in ghost code (what EDG
  itself refuses first is an EDG error: `frontend-error` with the EDG diagnostic, as Part G's pins of such forms did);
- mutual recursion between lemmas cannot be written without a prototype (record 0074, cold-read-2 should-fix 5): pin a
  lemma prototype followed by its definition as the form it is (refused, M8).
Every file: `// Pins:` with record 0074 item 16 (or 17, 18), `// Pre-registered from record 0074 ...` written before any
run. Write report 1 (the file list, counts, every UNSURE line) and hand back. Task 2 (move in, adjust to the reader's
messages, the run) comes later.

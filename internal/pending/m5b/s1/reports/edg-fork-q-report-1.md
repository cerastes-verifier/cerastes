# edg-fork-q, report 1: table T-Q (2026-12-23 ~03:35Z)

Table: `q/table-TQ.md`. Nothing in it blocks commit Q; step 2 goes on. The design and most rows are already run on a
working build (probes under `q/p/`).

- `first_decl` cannot be the test (TRUE for a specialization whose instance exists and for a used predeclared entity) [R].
  The check uses a new parse-state bit, set only where the declaration makes the routine; unset gives the error.
- One default taken, the advisor's to settle: a predeclared routine (`operator new`/`delete`, GNU `__builtin_*`) is never
  "first", used or not (row 9) [R].

**Decision for the orchestrator (found beside Q, in commit D's code, on the base).** A must-match attribute in the leading
position is silently lost by the later declarators of a declaration whose first declarator already has it:
`[[edg::r_pre(true)]] void aa(); [[edg::r_pre(true)]] void aa(), cc(), dd();` -> `cc` and `dd` have no attribute, rc 0 [R:
`q/p/f2.cpp`, `f2.out`]. `reconcile_must_match_attributes` unlinks the duplicate from `dps->prefix_attributes`, which the
next declarator copies. For cerastes: a leading `requires` (it can name no parameter: globals and constants only, `q/p/f3.cpp`
[R]) on a function without a body is then not checked at its calls, so a call that violates it could verify [I: cerastes not
run]. Fix I would make: a separate fork commit before or after Q, a few lines (the reconcile removes from a copy, the shared
list stays), with a test that fails on the base. About 30 minutes. Not made: it changes commit D's code; I wait for your word
and go on with Q.

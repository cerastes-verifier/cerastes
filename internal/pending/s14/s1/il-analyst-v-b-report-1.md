# il-analyst-v-b, report 1: the interface patch

**Outcome:** `build/s14/s1/il-analyst-v-b/iface.patch` stands (a patch against 97d618213d; it also applies to $W with Commit Q's changes: `git apply --check` passed). Not applied to $W. $W/src untouched.

## What it holds [R]
- vir.h: `KeptReject`, `KeptWalk`, `kept_walk`, `kept_walks`, `kept_reject_name`; `KeptAction{Kind::Step|GiveBack, walk}`; `Stmt::Kind::GiveBack`, `Stmt::walk`, `Stmt::kept_actions`; `place_give_backs(Program&)`.
- lowered.h/.cpp: `LExpr::Kind::Wand|PermOfWand|ForPermWand`; builders `wand(lhs, rhs)` (throws unless each side is a PredAcc of a `PW_` predicate or an `and_` chain whose leftmost operand is one), `perm_of_wand(w)`,
  `for_perm_wand(binders, w, body)`; `LStmt::Kind::Package|Apply` (`expr` a Wand, `then_body` the script), `LStmt::more_checks`; `is_predicate_name` accepts `PW_<name>__<id>`.
- emit.cpp: prints them. `package` without a script has no braces; a script may hold only Fold/Unfold/Apply; `check.viper_id` must be `package.failed` / `apply.failed`; `more_checks` on a fold/unfold line is a problem (Part F lifts it).
- lower.cpp: a `GiveBack` case in the ten switches (nothing / `nothing_runs` returns `after` / `stmt_touches` true); in `stmt` it is `internal_error` until il-analyst-l-b writes G.
- Placeholders to be replaced in my Step 2: `place_give_backs` does nothing; `check.cpp` refuses every `GiveBack` ("whose rule is not built"); `lemma_stmt_kind_ok` and `step_shape` already answer false.

## Checks run [R]
- Side tree build (Debug, the project's warnings, -Werror): rc 0, no warning. `format.sh --check`: clean after one reformat in `kept_walk`'s lambda.
- `cerastes-vir-selftest` of the patched build: 5282 lowering cases, 1642 rejection cases, 0 problems; `diff -rq` against `base0/st`: no difference.
- Printer smoke test (`il-analyst-v-b/emit_smoke.cpp`, `smoke.vpr`): the lines have the spike's forms (`acc(PW_node__0(v), write) --* ...`, `forperm a: Ref, b: Ref [...] :: false`); Silicon parsed it and reported only the
  expected "Packaging wand might fail" for the made-up program (one run under memrun, 3 s).

## For il-analyst-l-b
- Pass `write_perm()` to `pred_acc` for a wand's sides: a null amount prints without `, write`, the spike prints with it.
- `each_check` (lower.cpp) must visit `more_checks`; `lreads_heap` finds the PredAcc inside a wand by recursion only if it walks `a`/`b`.
- Apply with `git apply --exclude=src/vir/lower.cpp` if he has already written his own `GiveBack` cases.
- A self-test case with a kept walk must call `vir::place_give_backs(p)` before `check_program` (a no-op today).

## Decisions needed
None. Counsel calls: none. Processes: none left running.

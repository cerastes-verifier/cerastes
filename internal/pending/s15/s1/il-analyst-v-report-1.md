# il-analyst-v, report 1 (S15 session 1, 2026-12-25 ~15:28Z)

## Outcome
Done: interface notes (`S/interface-notes.md`, 15:20Z), the VIR code, the orchestrator's switch-case rule, table T-C (`S/table-t-c.md`).
[R] `flock .. cmake --build build/cmake` rc 0 with the edits (`-Werror`); pinned clang-format `--dry-run` clean on my three files; a scratch harness (`S/il-analyst-v/h.cpp`, hand-built programs through `check_program`) 31/31 `ok`.
NOT run: `cerastes-vir-selftest`, any `run_tests.py`, any regeneration, any verifier. Byte identity of today's programs is [I]: nothing sets the new fields yet.

## Files (only mine)
- `src/vir/vir.h`: `Stmt::freezes` (949), `Var::frozen` (996), `Param::frozen` (1163), `Function::mark_frozen` (1385), `Builder::with_freezes` (2412).
- `src/vir/vir.cpp`: `mark_frozen` (650), `with_freezes` (2007). `mark_address_taken` is unchanged: a frozen parameter's copy needs `mark_address_taken` AND `mark_frozen` (the latter sets `Param::frozen` too).
- `src/vir/check.cpp`: new `frozen_rules` (5812, called at 6332); `goto_problems` (14760): a skipped `Decl` of a frozen local is refused with or without initializer. Nothing of S14's middle column.

## Decisions I need from you
**A. Stores after the freeze are NOT refused by `frozen_rules`** (plan §3 item 2 says "no store, fill or copy into it afterwards (internal)").
After Commit 2 `*(int *)&k = 2` and `((int *)a)[0] = 3` are exactly `Store` through `&v`; refusing them would give an internal error where §2/item 13 want `permission`. Refused by name only (`Assign`, `AssignE`, a second `Decl`).
Proposed wording of item 2: "no write by name afterwards (internal); a store through its address is the lowering's `permission` row." I built that.

**B. The switch body is a JOIN, not covered by the case-label rule** [R: lower.cpp 23826 `switch_stmt`: 23886 the unmatched value jumps to `l_brk__n` without a `default`; 23902 the label stands BEFORE the body's scope exit 23906; `break` goes there too].
A frozen local declared directly in a switch body: a path that skips its freeze (`switch (n) { case 0: ; const int c = 5; f(&c); break; }` with `n != 0`; or `case 0: if (x) break; const int c = 5;`) reaches an exit that asks `perm == write / 2` while holding `write`: a FALSE `lifetime` error on a correct program (fail closed; an array's rows pass; no wrong program).
Options: (1) edg-backend's switch reader also refuses a frozen local directly in a switch body when the switch has no `default` or a `break` of it stands before the declaration (M8; braced case blocks, the usual form, unaffected), with a `frozen_rules` backstop from me (~20 lines); (2) the lowering handles the join: needs a row outside item 2's shape; (3) keep and pin as a known false error. I would take (1); it is new scope, so yours. Not built.

**C. T-C (Part C):** `TrustedPointerEq`, `pure_compares`, `may_write_through` do not lean on `const`. The read-only block rules do: "a write to a read-only block" and "... which owns what it is passed" (check.cpp ~12980, ~13070, ~13000) would answer a cast write to a static `const` array, `owns` lent one, and `free((void *)K)` with `unsupported_expression`, not `permission` [I]. (a) keep and pin, say so in record 0078; (b) lift them (needs a lowering check, not done). I would take (a). Tell Audit C.

## The orchestrator's question (2): order before the first label, and other ways past a `Decl`
- VIR: a switch body is a `Block` whose direct statements are `Case` markers and statements in source order. `check.cpp` 9454 admits before the first marker only a `Decl` without an expression.
- Lowering [R: `switch_stmt`]: scrutinee temp; `alloc_cell` for all the body's cells; reset of non-cell uninitialized locals; the dispatch `if`s; jump to `l_default__n`/`l_brk__n`; then the statements in source order with a label per `Case`. So statements before the first label follow an unconditional jump and precede every label: unreachable Viper. A freeze there would never run while the lowered-freeze set would hold the local: refused now (F12). The existing case-label rule (9405) counts only declarations WITH an expression, as the reader does.
- Ways INTO a block past a `Decl`: (a) a `case`/`default` of the body: F12; (b) a label nested deeper in the switch body: refused already (9469); (c) a forward `goto`: `goto_problems`, now with or without initializer; (d) a backward `goto` or one into a block, branch, loop or switch: refused already (`backward`, `enters`). `for`-init declarations stand in the block around the loop; `continue` and `return` leave with their exits inline. [I] nothing else in a structured VIR.
- A way PAST a freeze to a scope EXIT: item B only.

## Copying passes (briefing item 1) [R: grep of src/vir and src/backend]
- `Stmt` is never copied. Built by: `Builder` (`fresh_stmt`), `place_give_backs` (GiveBack and a wrapper Block; it may insert a `GiveBack` into a window: admitted), `in_front` (wraps a non-Block loop body; the statements themselves are kept), lower.cpp's synthetic `While`s (no `freezes`). A pass that dropped `freezes` is caught by F8.
- `Var`: created only by `new_local` (also `add_param`, `new_ghost_local`); never copied.
- `Param`: `add_param` (false); the encoder's direct-form getter and scratch functions re-add by name and type (false: `pure`, no body, right); the dispatcher and trusted method take the function TYPE's params (false, right); `FnType::params` is moved. A mismatch in a body is caught by F4.

## Self-test cases for il-analyst-L (`selftest_cases105.inc`)
Accepted by `check_program` (lowering cases should verify):
scalar with and without initializer; array with element stores (freeze on the last); structure with an array leaf, member stores; `ArrayZero` of a structure's array member as the freezing statement (on a local array's own address it is refused by an older rule: use `zero_filled` and the `Decl`); two arrays declared before either's stores, with a temporary and a scalar between; a by-value frozen parameter; a switch body with the declaration behind the last label (with `default`: see B).
Accepted by `check_program`, must FAIL in lowering: a `Store` through `&k` after the freeze (`permission`); a store into the frozen array (`permission`).
Refused (substring of the text):
| case | substring |
|---|---|
| frozen, no cell | `is no cell` |
| frozen compound literal / owning | `is owning, a ghost or a compound literal` |
| array of structures; structure with a matrix member | `has a type whose const share is not given up` |
| `Param::frozen` set, the copy not | `disagree on being frozen` |
| frozen parameter, no body | `of a function without a body` |
| freezes a non-frozen local; freeze in a nested block; freezes a parameter | `which is no frozen local declared before it in the same block` |
| two freezing statements | `a second statement freezes` |
| frozen, no freezing statement | `is declared and never frozen` |
| freeze on an `ExprStmt` | `is neither its declaration nor a write into it` |
| between: `p = &a[0]`; a `return`; the last store's value reads `a[0]` | `is not of its initialization` |
| `Assign` by name; `AssignE` in a nested block; a frozen parameter assigned | `a write by name to the frozen local` |
| switch: a label behind the declaration; the declaration before the first label | `a case label behind the declaration of the frozen local` |
| `goto in; const int a[2]; in:` (no expression) | `skips a declaration to reach` |
and its accepted twin: the same `goto` over an array that is not frozen.

## For others
- edg-backend: the user's `goto` message needs nothing (it comes from `goto_problems`); the comment in `verify_main.cpp` ~586 ("a goto past a declaration with an initializer") should add "or of a frozen local".
- Commit 2: vir.h ~982 and ~1103 say `check_program` refuses `owning` over `const`; it cannot (VIR types carry no qualifier). Reword then (mine).

## Counsel calls
None. Processes started and left running: none.

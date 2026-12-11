# il-analyst report 1 (M4.5f3 session 3, Part G, Task 1): the VIR form of ghost locals and ghost assignments

Outcome: the design note is written, `build/m4.5f3/s3/il-analyst/g-vir-form.md` (read it: it is the contract the edg-backend builds the reader against). No file under `src/` or `tests/` was
edited; nothing is running. One verifier run (the probe below) of my three.

## The form (details and evidence in the note, sections 1 to 5)
- **New statement kinds `GhostDecl` and `GhostAssign`** (appended after `Unfold`) over the existing fields `var`, `expr`, `loc`; **`Var::ghost`**, set only by a new `Function::new_ghost_local(name, type, loc)`; Builder:
  `ghost_decl(var, init, loc)`, `ghost_assign(var, value, loc)`. Not a flag on `Decl`/`Assign`: 22 sites compare `kind == Decl/Assign` and would take a ghost statement for a real local; four switches over `Stmt::Kind` have no `default` and stop the build.
- The expression is an annotation expression checked as a `check`'s (`Ctx::Annot` + `in_check_`, no quantifier position marked); the reader builds it as `annotation_statement` builds a `check`'s (`encode.cpp:28413-28455`). Rows are drawn at the nodes' positions, as a `check`'s.
- `check.cpp` (G1 to G10): only a direct statement of a Block; ghost `Var` of type non-enum `Int` or `seq_type_ok`, initialized, not address-taken/owning/param copy; value type equals var type; a `Local` of a ghost accepted only in a `check`, a ghost statement
  or a loop invariant (never code, a loop condition, a measure, a contract, `assert`, a case value, under a quantifier); no `Decl`/`Assign`/`AddrOf`/`AssignE` of one; `goto_problems` and the switch-body rule count a `GhostDecl` as a skipped declaration (item 15's "jump past" must-fail).
- Lowering: `ghost_stmt` = the expression's rows, then `v_g := <value>` (one `LStmt::Assign`); the Viper local is declared by the existing locals loop (`Seq[Int]` for a sequence); no flag, no scope row. Matches S60 (d)'s `fill_ones`.
- Loops: `scan_assigned` (`vir.cpp:477`) gets both arms, so a ghost assignment is a write of the loop (havoc; the automatic range invariant: existing `in_range` for an `Int`, and `sq_in(v, lo, hi)` replacing A3's `internal_error` placeholder at `lower.cpp:26803` for a sequence); `writes_in` records no heap write (S1).
- Sites: 15 `Stmt::Kind` switches (4 exhaustive; 11 with a `default`, each gets an explicit arm and loses its `default`: behaviour-neutral, proved by `vprdiff` and the self-test), ~20 generic recursive walkers (no edit, reasoned), E1 to E4 and T1 to T5 (no new `Expr` kind: no edit). Table: note section 7. One site is the edg-backend's: `encode.cpp:28168` `list_derefs_stmt` (add `GhostDecl`/`GhostAssign` with `Check`'s arm).

## Decisions and gaps for you (note sections 0 and 8)
1. **Item 17 (getter application in a `check` and in ghost code) is not in my plan line and not reader-only.** `build/cerastes verify` on `build/m4.5f3/s3/il-analyst/probe_getter_check.c` printed
   `line 27: error #cerastes-unsupported_annotation: a call of the getter "node_values" in a `check` (...M8, record 0070 item 8)`; VIR refuses it too (`check.cpp:8283-8288`, `lower.cpp:33000-33008`). The VIR half (step G6, about 80 lines + cases: allow in `apply()` when `in_check_`; `apply_check_getter` with the held row `perm(P(arg)) > none` as a `permission` obligation at the application, as `apply_inv_getter` frames it) is designed in section 6. **Default if you say nothing: not built, item 17 pinned M8, the reader keeps its refusal.** Tell me yes/no before Task 2, and tell the edg-backend.
2. **The lint refuses a `Seq[Int]` local** (`scripts/lint_viper.py:316` and `:16859` say a ghost local "is Part G's and stays refused") [I: not run]. The plan's Part G line has no lint-owner. Every Part G C test with a sequence ghost local would fail the lint until someone widens it (`var n: Seq[Int]`, `n := <prelude application>`, an invariant `sq_in(n, lo, hi)`, a user invariant naming the local). Integer ghost locals are plain locals and are unaffected.
3. Refused as deviations (home M8, VIR backstop plus the reader's own refusal): `decreases` naming a ghost local; `bool`, enumeration, pointer or array ghost types.
4. Reader refusals the VIR cannot see (edg-backend): attribute on a ghost declaration, `throw`, unbraced `if`/loop body, `for` init/condition, wrong entity mapping (VIR identity is by `Var`).
5. New file for Task 2: `src/viper/selftest_cases63.inc` (+ the include and one `define_ghost_cases()` call in `selftest.cpp`): it needs `git add -N` when created. Cases `ghost_*`: plan in section 9.

State file: `build/m4.5f3/s3/il-analyst-state.md`. Context so far is moderate (about 200k tokens); I can do Task 2 myself.

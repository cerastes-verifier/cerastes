# il-analyst-L report 1: the lowering half of Part U (2026-12-27)

**Outcome: built and green.** [R] Self-test: 5881 lowering cases, 1876 rejections, 0 problems; all 14 `s18u_*` lowering cases pass in Silicon (`run_tests.py -j 1`, "14 passed, 0 failed"); the 11,734 files of `S/base/st` are byte for byte the same (only the 28 `s18u_*` files are new); clang-format check on my three files ok. Not run: the corpus (the encoder half is edg-backend's).

## What is in (nothing committed; new file `git add -N`ed)
- [R] `src/vir/lower.cpp`: new member `unfold_condition` (a positive reader of its own, no rows, no checks, only Viper variables and literals) and `when` in `inserted_unfold`: `held = C && r != null`; absent: today's text. `internal_error` (record 0073 item 19) for `when` on a variable's step or an `at_head` step, or of a shape the reader does not read.
- [R] `src/viper/selftest_cases111.inc` (mine, then il-analyst-V's reject cases appended) and 3 lines of `selftest.cpp` (include, two `define_` calls).
- [R] Cross-check `S/il-analyst-L/xcheck/` (scratch): 30,000 generated expressions, 24,505 admitted by `chain_condition`, all read, none with `?`, `perm`, `loc(` or `+` in the guard's conjunct; 5,495 refused, none read. Local FLAGS were not generated: the reader tests `address_taken` only, `check_program` also refuses owning, ref_to_uninit, frozen, zero-filled, compound literal.
- Text: the term is the statement's own, except a wrapped truth value (`BoolToInt`), written as the truth value (the guard has no `?:`).

## One case's text [R] (`s18u_unset_link_under_false_verifies.vpr` L84; L87 is the statement's own row)
`if ((((((v_have__1 != 0) && (v_m__2 != null)) && (perm(loc(member(v_m__2, 1), 0).v_ptr_struct_0_node) > none)) && ... >= write)) {`
`assert (v_have__1 != 0) ==> (v_m__2 != null)`
Its twin without `when` fails `permission` at the written `unfold` (question 1210's false alarm, in VIR); a `when` that does not cover the read fails `permission` at the read.

## For the orchestrator
1. **A gap against interface-U, not closed:** a `when` on a WRITTEN `unfold` has no backstop in lowering (`check_program` refuses it: `s18u_check_condition_on_a_written_unfold_refused`). The hunk is in `fold_stmt`, outside my functions. I would add, after `if (s.inserted) {...}`: `if (s.when != nullptr) { internal_error(s.loc, "... (record 0073 item 19)"); return; }`.
2. The reader reads il-analyst-V's amendments (a) to (d) of item 19's list (V's report 1); if one is dropped, the reader stays a superset behind `check_program` unless trimmed.
3. [R] `AGENTS.md` and `.codex/` appeared untracked in the worktree at 16:09:05 local; I did not make them. Do not commit them blindly.

**Counsel calls:** none. **Processes:** none left running.

## Addendum (orchestrator's answers to report 1)
[R] Item 1 is closed: `fold_stmt` refuses a `when` on a written `fold` or `unfold` right behind its `if (s.inserted)` block (internal_error, record 0073 item 19). Rebuilt through the lock (rc 0); self-test 5881 and 1876, 0 problems; the 11,734 files of `S/base/st` unchanged. Silicon not rerun (the hunk changes no emitted text). edg-backend told that `lower.cpp` is final. Amendments (a) to (d) kept; `AGENTS.md`, `.codex/` are the owner's.

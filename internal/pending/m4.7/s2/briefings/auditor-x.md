# Audit X (M4.7 session 2, Part X before Commit 2). Time box: 60 minutes

You are the soundness-auditor, a fresh instance. Read-only: write only under `$S/audit-x/` (shell heredoc; the report as
`report.md`; a wrong program that verifies goes in at once). `W=/home/mborland/Documents/cerastes/cerastes/.claude/
worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`, `$S/briefings/part-x.md` (the rule), record 0076 item 8,
`$S/advisor-report-2.md`, `internal/pending/m4.7/planning/advisor-read.md`. Never call the advisor. Snapshot, worktree and
binaries: `$S/snap-x1`, `$S/audit-x-wt`, `$S/frozen/x1/`; the diff `git -C $W diff refs/tmp/m4.7-s2-c1 $(cat $S/snap-x1) -- src`; at most 2 verifier runs at a time.
**Attack:**
1. An escaped function the rule misses for a declared-only function: linkage, C++ linkage, a helper reached only through an
   escaped one, a function converted only in a contract, `main`'s own callees; a declared-only function that lacks an atom
   (declared in a block, redeclared, `noreturn`, called only from a contract's `old`, variadic); a caller that keeps a value
   over the call (loops, `held` groups, `?:`, two calls in one expression).
2. The two methods or a declared-only function with one atom twice (its `requires` infeasible: put `CERASTES_CHECK(0)`-like
   probes behind the call, at the entry of a caller, and behind a call of a function that takes atoms by two rules at once).
3. **X2:** 0054's rows skipped where they were needed: a written contract of the same shape; a global that is not a `static`
   local; a double free, a leak, a use of a freed block through a declared-only function that calls back; two owning `static`
   locals; a structure with two owning members; a user's `ensures` that hands over a fresh block beside the clause; **every
   way a covered `static` local escapes the refusal** (the address handed out through a member, a pointer parameter, a
   global, a loop, a second function; the address of a member or an element of it).
4. **X3:** a function pointer in a declared-only signature: K read wrongly in one declaration; a result used with another K; a
   recursion through it that is not refused; the returned value believed non-null or known.
5. The output atom of a declared-only function covered by a `static` local: a correct program rejected (say how common), a
   wrong one accepted (`a != b` of two results).
6. What the record says is trusted is all that is trusted.
7. **What the builders name:** the pairwise assert skipped when EITHER site of the pair is rooted at a `static` local
   (`$S/il-analyst-c-report-1.md`, "For Audit X"); the predicates `static_brings_block`, `static_covers_output`,
   `static_can_hide_block` (`src/vir/vir.cpp`) used by both sides: is each at least as wide as the lowering's `cov_of` and
   `closure_cover`; `fn_callers_` for the callers of a declared-only function whose signature mentions K (a first form missed
   the edge and three recursions verified: look for the shapes that still miss it: a call in an initializer, a condition,
   through another declared-only function, a lemma, K in the result only, K under a typedef).
**Known, not findings:** `$S/il-analyst-c/probes/p2.c` (a leak missed beside an `owning` parameter of a function without a body:
older than this row, it goes to the owner); a covered output of an exported function read as fresh by another unit
(advisor-report-2, finding 4). The tests of the part are in `$S/part-x-tests/` (not in the tree; the test-mutator repairs six
of them); the lint is lint-owner-c's and not in this audit.

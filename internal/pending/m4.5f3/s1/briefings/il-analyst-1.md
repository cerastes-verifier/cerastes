# il-analyst (the holder of `lower.cpp`), M4.5f3 session 1: Commit R's VIR lines, then Part A1 (loud plumbing)

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1, §2 (record 0074's rule text: items 1 to 7 and **11**, the
S60 table), §3 (Part A: A1, A3, the proofs, Audits A1 and A); `internal/pending/m4.5f3/planning/backend.md` §1, §2 and
**§7 (the silent traps T1 to T5, E1 to E4, S1 to S3, A1, A2, D1)**; record 0062 items 5 to 9
(`internal/decisions/0062-pure-functions.md`: VIR, the `pf_` function, the rows at an application, `f__wf` and its
facts, the definition check).

**Your files:** `src/vir`, `src/viper` (you are the one holder of `src/vir/lower.cpp`), the VIR self-test cases
(`src/viper/selftest*.cpp`, `selftest_cases*.inc`); scratch under `build/m4.5f3/s1/il-analyst/`. **Machine share: 3
verifier runs.** Role name for report and state files: `il-analyst`. The edg-backend owns `src/backend` and
`src/driver` (the reader's side of each part); the lint-owner owns the lint.

## 1. Now (read-only until the orchestrator opens `src/`): the A1 survey

Part A1 is **loud plumbing, behaviour-neutral**: `vir::Type::Kind::Seq` with its element type (`Type::operator==`
compares elements: T1), `LType::SeqInt` printed `Seq[Int]` (T2, T5), the `Expr` kinds for the sequence operations and
for sequence equality, and at **every** site that switches on a type kind, an `LType`, an `Expr` kind or a `Stmt`
kind, either an explicit branch for the new enumerators or an internal error, before any sequence can reach it (item
11). Nothing produces a sequence yet, so the regeneration must stay byte-identical, the self-test unchanged, the
rejection corpus unchanged.

Survey now, without editing: (a) every site of `backend.md` §7 (T1 to T5, E1 to E4, S1 to S3), re-read at today's
line numbers; (b) **a fresh grep of your own** for every `switch` with a `default:` arm and every if-chain that ends in
a fallback over `Type::Kind`, `LType`, `Expr::Kind`, `Stmt::Kind` in `src/vir` and `src/viper` (and list the ones in
`src/backend` for the edg-backend: `value_reads_memory`, `list_derefs_stmt`, …); (c) for each site, the branch you will
write (explicit handling, or `internal` error naming the site) and why that is fail closed. (d) Your proposal of the
VIR forms: the `Type` (kind `Seq`, element `const Type*` of an integer type), the `Expr` kinds (one per operation of
record item 2, or one kind with an operator field: say which and why; `==`/`!=` of sequences as their own kind, never
the integer `Eq`), what `reads_heap` says of each (a sequence expression reads memory exactly when an operand does), and
the `Builder` functions. Write it to `build/m4.5f3/s1/il-analyst/a1-survey.md` and report it (`il-analyst-report-1.md`).
The auditor's Audit A1 later checks the sites against its own fresh grep, so the list must be complete.

## 2. Commit R, your lines (after the orchestrator says the baseline is in)

`build/m4.5f3/s1/briefings/commit-r-homes.md`: the table and the rules (string-only, no line added or removed).
Yours: `src/vir/vir.h:347`, `src/vir/check.cpp` (1516, 2613, 2653, 6762, 6889, 6893, 6919, 7082),
`src/viper/selftest_cases34.inc:1415`, `selftest_cases36.inc:2639`, `selftest_cases37.inc:73`. If a self-test case
compares a message text you change, say so (the self-test must stay unchanged in verdicts; a changed expected text in
a case is part of the rewording and is listed).

## 3. A1 (after the orchestrator files record 0074)

Build it from your survey; prove it (`scripts/regen_vpr.py --out build/m4.5f3/s1/a1/vpr` and `scripts/vprdiff.py`
against `build/m4.5f3/s1/base/vpr`: no difference; the VIR self-test against `build/m4.5f3/s1/base/selftest`; the
rejection corpus by the edg-backend); `scripts/format.sh --check`. Then A3 (the prelude, items 4 to 6 in the lowering,
`pf_` and `hva_` with `Seq[Int]`, the emitter, `check.cpp`'s rules), briefed then.

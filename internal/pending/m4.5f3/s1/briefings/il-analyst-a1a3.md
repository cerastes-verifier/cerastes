# il-analyst, M4.5f3 session 1: Part A1 (now), then Part A3

Record 0074 is filed: `internal/decisions/0074-ghost-sequences-and-ghost-code.md`. It wins over the plan. Read items
1 to 7, 11 and 19 closely, and the facts table (P91, S60).

**Answers to your report 1's questions** (now in record item 11): (1) `SeqLen` has the VIR type `size_t`;
`check.cpp` identifies its position positively: an exact position of item 6 (an operand of a comparison, a measure, the
bound of an item 5 row) or directly under item 6's `conversion` row; anywhere else an internal error. (2) Eight kinds.
(3) `Type::str` prints `cerastes_seq(T)` everywhere. (4) Yes: one new `selftest_cases*.inc` with the A1 cases,
additions only (tell me its name; if it changes `object_identity.py`'s TU constants, say so).

## A1 (loud plumbing, behaviour-neutral): now

Build it from your survey (`build/m4.5f3/s1/il-analyst/a1-survey.md`): the type kind, `LType::SeqInt`, the eight
`Expr` kinds and their `Builder` functions, and at every site of the survey an explicit branch or an internal error
naming the site. Nothing produces a sequence yet. **Proof** (on one build, with your builds held; freeze it into
`build/m4.5f3/s1/frozen/a1/`): `scripts/regen_vpr.py --out build/m4.5f3/s1/a1/vpr --cerastes <frozen a1 cerastes>` and
`scripts/vprdiff.py` against `build/m4.5f3/s1/base/vpr` (no difference); the VIR self-test against
`build/m4.5f3/s1/base/selftest` (the old cases' outputs identical, the new cases listed); `scripts/rejections.py
<out> --base build/m4.5f3/s1/base/rejections.txt --bin-dir <frozen a1>` (no difference); `scripts/format.sh --check`.
Report as `il-analyst-report-2.md` with the commands, the outputs and `git diff --stat`, and the list of sites with
the branch each got (the auditor's Audit A1 checks it against its own grep). The edg-backend's encoder sites for A1
(`value_reads_memory`, `list_derefs_stmt`, …: your survey's list) are the edg-backend's; tell me if any needs a
change in A1 rather than A2.

## A3 (after Audit A1's snapshot is cut; I will say so)

The prelude (record item 11; the canonical text is `build/m4.5f3/s1/s60/prelude.vpr`, from spike S60, printed once,
only in a program that uses a sequence, always that text); items 4 to 6 in the lowering (the element range `sq_in` as
the implied `requires` of a sequence parameter and the implied `ensures` of a sequence result, proved with the body;
fact (i) for a sequence-valued application in `__wf` as for an integer one; `_of`'s element `conversion` rows; the
`out-of-bounds` rows of `_at`, `_take`, `_drop`, each at its C position with its own text; the length's `conversion`
row); `pf_` and `hva_` with `Seq[Int]` formals and results; the emitter; `check.cpp`'s rules (the element type at every
sequence node; `SeqLen`'s positions; `pure_body_rules`). Each step with self-test cases. The lint-owner builds item
19's rules against the same prelude text and will ask where a sequence result's element range is written (an `ensures
sq_in(result, lo, hi)` line, a `// cerastes:result` tag, both?): decide it with the record's item 4 and tell me.

## A3 addendum (for the fresh il-analyst who builds A3; 18:51)

A1 is done and frozen (`build/m4.5f3/s1/frozen/a1/`, snapshot `refs/tmp/f3-a1`; your predecessor's report
`build/m4.5f3/s1/il-analyst-report-2.md` and state file `il-analyst-state.md`: take it over). Audit A1 runs on the
snapshot beside you: its findings may come back as fixes to A1 in your files; do them first when they come. Start A3
now. Inputs beyond the section above:
- **S60's fixtures are the target shapes:** `tests/viper-smoke/memory/s60_*.vpr` (and `build/m4.5f3/s1/s60/fixtures/`
  for (b) and (c)): the prelude, `pf_` functions with `Seq[Int]` formals and results and their implied `sq_in`
  lines, `__wf` methods with `Seq[Int]` `hva_` ghosts and fact (i) as `sq_in(<ghost>, lo, hi)`; the reports
  `build/m4.5f3/s1/il-analyst-s60-report-1.md` and `-report-2.md` (when written).
- **Your predecessor's A3 list:** the `is_int()`-guarded range facts for method formals and results, `pf_` formals and
  the `hva_`/`hvq_` keys silently skip a sequence (lower.cpp:31519, 31556, 32047, 34305, 34469-34510 at the base):
  each gets item 4's implied `requires`/`ensures` or fact. The `seq_a1_*` refusal cases that A3 retires: list them.
- **Silicon checks a function application's precondition natively where an `ensures` is exhaled** (S60 (b)): the
  implied `requires` of a sequence parameter must be an explicit row at each application (record item 4: category
  `precondition`, at the application) before the exhale, as 0062 item 7's rows are, so Silicon's own check never fires
  first. The same for `has_forall` at lower.cpp:33559 (S60 (a)'s note for Audit A): a Viper-only `sq_in` quantifier
  must not slip past the fact (ii) skip list.
- **Decide and report the emitted shape of the implied facts** (the lint-owner builds its G rule on it: its question
  Q5): the `pf_` function's `ensures sq_in(result, lo, hi)` line (with the `// cerastes:result` tag or not), the
  application row, the `__wf` fact. Message the orchestrator the shape as soon as it is fixed.
- **Part A's tests** (the test-mutator's, `tests/annotations/{,negative/}seq_*.c`, 74 files, not yet run) are the
  acceptance: read `build/m4.5f3/s1/test-mutator/part-a-tests.md` for what each expects. The run is the
  orchestrator's to schedule, on a frozen build of A2 + A3.

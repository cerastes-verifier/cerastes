# edg-backend (a fresh instance), M4.5f3 session 1: Part A2, the reader's side of sequences

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent); `build/m4.5f3/s1/edg-backend-state.md` (your
predecessor's state: the build, the baseline, the frozen binaries, its cautions) and its reports
`build/m4.5f3/s1/edg-backend-report-2.md` (P91: the IL shapes of the type and each operation, the native check, the
proposed header text) and `-report-3.md` (Commit R's proof: the method you will repeat); **record 0074**
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`): items 1 to 7, 11 and 21 closely, and §1 of the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` ("Form built" / "Not built"); record 0062 items 2 to 4 and 7
(`internal/decisions/0062-pure-functions.md`: what a read `pure` function is, applications); `internal/pending/m4.5f3/
planning/backend.md` §1, §2 and §7 (the encoder's sites: `value_reads_memory`, `list_derefs_stmt`, A1 and A2 traps);
`internal/pending/m4.5f3/planning/cold-read.md` S3 and NOTE 4 and 8 (the name lists and checks; `&cerastes_seq_at(…)`
and `cerastes_old(cerastes_seq_at(…))` compile natively and must be refused); the il-analyst's survey
`build/m4.5f3/s1/il-analyst/a1-survey.md` (the VIR forms: `Type::Kind::Seq`, the eight `Expr` kinds `SeqEmpty`,
`SeqOne`, `SeqLen`, `SeqAt`, `SeqCat`, `SeqTake`, `SeqDrop`, `SeqEq`, the `Builder` functions; its §1 lists the
encoder sites for you).

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md` (P91's shapes go there, chapter M4.5f3). **Machine share: 1 verifier run.** Role name:
`edg-backend` (reports `edg-backend-report-<k>.md` from k = 4 on; state file `edg-backend-state.md`, which you take
over and keep). The il-analyst (holder of `src/vir`, `src/viper`) builds A1 (the VIR plumbing) and then A3 (the
lowering, the prelude, the emitter, `check.cpp`'s rules) beside you; agree the `Builder` calls you use with it through
the orchestrator or its report files, never by editing its files.

## A2, in this order (positive identification throughout; anything not named is refused)

1. **`<cerastes.h>`:** the P91 header text (report 2, "Proposed header text"), with `_concat`'s cast type
   `__typeof__(1 ? (a) : (b))`, placed after the annotation macros; the type and operations outside the
   `CERASTES_ATTRIBUTES_` branch (they compile natively), `CERASTES_GHOST` and `CERASTES_LEMMA` inside it with their
   native forms empty. **Not yet:** a use of `CERASTES_GHOST`/`CERASTES_LEMMA` reaches today's EDG as an unknown
   attribute; that stays so until Part E (the pin) and Part G/L. The header still compiles natively with `-Wpedantic`
   in C23 and C++20 (the test-mutator's harness case checks it).
1b. **The `typeof` excusal** (record 0074 item 2, "The `typeof` copies"; your own experiment, report 4): extend
   `annotation_checks.cpp`'s excusal (2316-2460) with the three shapes, the position tests and the re-scan of excused
   sub-expressions, exactly as the record says and no wider; its must-reject twins (the record names them) go to the
   test-mutator. Audit A attacks it as audit B attacked 0069 item 11.
2. **The name lists:** the specification-function list (`il_query.cpp`, `is_spec_function_name`/`is_spec_routine`)
   gains the four `cerastes_seq_*_` routines; the protected names (`annotation_checks.cpp`'s `is_protected_macro_name`,
   `src/driver/edg_args.cpp`'s `is_cerastes_name`) gain `cerastes_seq`, each operation macro, `cerastes_seq_tag_`,
   `CERASTES_GHOST`, `CERASTES_LEMMA` (0008 item 2, 0011 item 2), each with a must-reject test (the test-mutator
   writes it; tell it the names).
3. **The type's recognition** (item 1): a pointer to a routine type returning an integer type `T` that is not `bool`
   and not an enumeration, with exactly one parameter, a pointer to the incomplete structure `cerastes_seq_tag_`
   **declared in `<cerastes.h>`** (its declaration's position is the header's; a user's own `struct
   cerastes_seq_tag_` is refused, and so is any other function-pointer type, as today). Typedefs of the type are
   read through. `bool` and enumeration elements: refused, tag `sequence` (new: `diagnostics.def` line, message naming
   the rule and "M8").
4. **The operations** (item 2): each read by its routine and its constant first operand (P91 (a)), the reader typing
   every operand itself: `_concat`'s two operands and `?:`'s two arms and `==`'s two sides of one `cerastes_seq(T)`
   (the same `T`); `i` and `n` integers (not sequences, not pointers); each `_of` element an integer, converted to `T`
   (the lowering gives it a `conversion` row: item 4); `_at`'s result of type `T` and never an lvalue (`&`, `++`,
   an assignment, `cerastes_old` over it: refused). Every other operator, conversion or use of a sequence: `sequence`.
5. **Where a sequence may stand** (item 3): a `pure` function's body and contract, a getter's `cerastes_unfolding`
   (Part B builds getters: refuse a sequence-valued getter until then, the message naming Part B), a function's
   `requires` and `ensures`, a loop invariant, a `check`, a `decreases` as `cerastes_seq_len(E)`; in code
   `spec_call_in_code`. A sequence as a member, a global, an ordinary local, an ordinary function's parameter or
   result, behind a pointer or a cast: refused (`sequence`, M8; a ghost local is Part G's: refused until then, the
   message naming Part G).
6. **The length** (item 6): `cerastes_seq_len(s)` exact as a comparison operand, a measure, a row's bound; anywhere
   else the VIR carries the `conversion` row "the length fits `size_t`" (agree the VIR form with the il-analyst:
   `check.cpp` identifies `SeqLen`'s position positively).
7. **Sequence-valued `pure` functions** (item 7): parameters and results of `cerastes_seq(T)`; the measure
   `cerastes_seq_len(s)` of a sequence parameter; `E` may read elements of a range parameter and build a sequence from
   them; applications' arguments may be any sequence expression the site may hold.
8. **The refusal of a sequence is lifted last**, after every rule above has its refusal and its test list.

Every refusal has a test (the test-mutator's; it has a list of about 60 Part A files at
`build/m4.5f3/s1/test-mutator/part-a-tests.md`: check your messages and tags against its pins and tell the
orchestrator of any mismatch). Build with flock. **Proof before Commit 1** (the plan's §3 "Proofs"): `vprdiff`
against `build/m4.5f3/s1/base/vpr` (no existing program's Viper changes: the prelude is printed only for a program
that uses a sequence), `rejections.py --base` (no existing outcome changes; the new tests add runs), the VIR
self-test, `run_tests.py --check-headers`, `scripts/format.sh --check`. Report each step with its commands and
outputs. Stop and report on any existing program's Viper, map or outcome that changes.

# edg-backend (M4.5f3 session 6): Part X, the C++ class `cerastes::seq<T>` (record 0074 item 12), the reader alone

Read first: `build/m4.5f3/s6/briefings/common.md` (the rules; they bind you). **Your files:** `src/backend`,
`src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`, `internal/il-inventory.md`. **A change to
`src/vir` or `src/viper` is a STOP** (the plan's §9): Part X reads the class into **exactly the VIR the C spelling
makes**. **Machine share:** 6 concurrent verifier runs. Role name `edg-backend-x`: report
`build/m4.5f3/s6/edg-backend-x-report-<k>.md`, state `build/m4.5f3/s6/edg-backend-x-state.md`, scratch
`build/m4.5f3/s6/edg-backend-x/`. Never run `scripts/format.sh` without `--check` (format with `. build/env.sh;
"$CERASTES_CLANG_FORMAT" -i <files>`). Builds: `flock build/m4.5f3/build.lock cmake --build build/cmake`.

**Read:** the plan `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1, §6 (Part X), §9; record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 1 to 8, 11, **12 whole (with its revision (a) to
(e), session 6)**, 15 to 17, and its facts rows P92 and P92b; P92's report `build/m4.5f3/s6/il-analyst-p92-report-2.md`
(the IL table, the lookalikes, today's refusals, the IL fields) and P92b's `build/m4.5f3/s6/il-analyst-p92b-report-1.md`
(V1: the copy shapes, the ghost-assignment shape, the new reader shapes, `back()`/`last(n)`, the template exemption);
the previous edg-backend's state `build/m4.5f3/s6/edg-backend-state.md` (the probing recipe; the question 1 fix in
`encode.cpp`'s `seq_row_loc`, which is being extended now and will be committed before you edit `src/`).

## Step 1 (now, about 45 minutes): the design, report 1, no edit

Read the reader's C-spelling code (`encode.cpp`: `seq_shape`, `seq_vtype`, the sequence-operation reader, the places
(`sequence_place_text`), the ghost-local and ghost-assignment rules about lines 28741 and 28806, the lemma-parameter
rule; `annotation_checks.cpp`: the specification-routine lists, R4a's `typeof`-copy excusal, `ghost_assignment_value`
about line 3945 and its callers about 4549 and 4643; `il_query.cpp`'s specification list) and write the design:
1. **Identification** (positive, item 12 (e)): the class type (implicit instantiation, `is_specialized` false, template
   the header's `seq` in namespace `cerastes`, declared in the header by its physical path as `seq_shape` checks the
   tag); each routine (the instance of the header's member: constructors by their three shapes plus the copy
   constructor, `operator=`, `c_seq`, `size`, `empty`, `operator[]`, `front`, `back`, `first`, `last`, `subseq`,
   `operator+`, `operator==`; `defined` false, not specialized, the template chain ending at the header's prototype).
   Everything else that touches the class is refused (`sequence`, a message naming what was found).
2. **The VIR of each use**, by the C macro it equals (item 12's meanings, (d) for `back`, `last`, `subseq`; `empty()`
   as `_len(s) == 0` with the length exact as a comparison operand; `!=` as `Not` over the equality; the reversed
   mixed `==` read in source order), every copy, conversion in and `c_seq()` as the identity, a construction as
   `_empty` or `_of` with each element's `conversion` row to `T`.
3. **The places** (item 3 with the class): a `pure` function's parameter and result (today `unsupported_declaration`:
   a struct by value), a getter's value, a lemma parameter (today `unsupported_declaration`), a ghost local (today
   `cerastes-ghost` at `encode.cpp:28741`) and a ghost assignment through `operator=` (P92b: the statement is a
   `ref_indirect` over the call; today refused by the shape rule), a contract's result name, `decreases s.size()`,
   `cerastes_old_value(g(p))`; the `enk_temp_init` and `dik_class_result_via_ctor` shapes inside annotation
   expressions (today refused as `enk_temp_init`). And the refusals by place: an ordinary local, a data member, a
   global, a parameter or result of an ordinary function, a pointer or reference, `sizeof`, `decltype`, `new`, an
   array, a derived class, `cerastes::old(...)` of the class, a folded aggregate constant of the class, a move
   constructor, a user's `operator=`.
4. **Code:** the class's routines are specification routines: a use in code is refused (`spec_call_in_code`), as
   the C operations' are. Say how R4a's `typeof`-copy excusal treats `s.c_seq()` inside `_concat`, `_take`, `_drop`,
   `_at` (P92b: today R4a reports nothing there because `c_seq` is not on the list; once it is, either excuse the
   copy by the same positional rule or refuse the mixed form: choose fail closed and say which).
5. **The proof plan** (below) and an estimate.
Hand back report 1 and wait for the orchestrator's go (it also tells you when the question 1 commit is in).

## Step 2 (after the go): build it

The header first: P92b's block `build/m4.5f3/s6/p92b/class-block-v1.txt` into `include/cerastes.h` before the line
`// Ghost code (decision 0074 items 13 to 18)` (P92b's whole formatted header `build/m4.5f3/s6/p92b/final/
cerastes.formatted.h` shows the place; `diff` it). Then the reader. **Proof** (freeze `build/m4.5f3/s6/frozen/x<k>/`
for each proof build; the orchestrator names the build the tests run on): regeneration against
`build/m4.5f3/s6/base/` and the question 1 commit's own regeneration (every existing `.vpr` and map byte-identical:
the header's new C++ block must change no existing program; a difference is a STOP); the VIR self-test identical;
`scripts/rejections.py --base` (no tag or line changes) and `rejtexts.py` (list every text change: none expected);
the walker listings (`cmpwalk.py`, as the baseline: none changed); `scripts/format.sh --check`; `run_tests.py
--check-headers`. **The twin proof:** for the ten C tests the test-mutator rewrites with the class line for line
(`build/m4.5f3/s6/briefings/test-mutator-x.md` §6), compare each pair's emitted Viper (`--keep-vpr`): identical but
for names and positions, or list each difference with its reason. Report 2: the diff by function, the identification
code's rules, each refusal's tag and text (the test-mutator's pins need them), the proofs' numbers,
`internal/il-inventory.md`'s new chapter section (P92's and P92b's shapes), and anything you refused that item 12
says is built (a deviation: say why).

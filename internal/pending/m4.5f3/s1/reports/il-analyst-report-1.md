# il-analyst report 1 (M4.5f3 session 1): A1 survey and Commit R VIR lines

Outcome: the A1 survey is written (`build/m4.5f3/s1/il-analyst/a1-survey.md`, the full text; scripts and listings beside it). Commit R's VIR
lines are done (12 comment/string lines, 5 files, none added or removed) and the VIR self-test output is byte-identical to the base. No A1
code written (waiting for record 0074). No processes left.

## Survey headline [R = read this session]
1. Design rule: every new Expr kind keeps its operands only in `a`/`b`; `_of(T,e1..en)` becomes `SeqCat(SeqOne(e1),...)` (= prelude `sq_one`/`sq_cat`).
   The walkers recurse `{a,b,c}`+`args` generically [R: reads_heap vir.cpp:1990, has_effect/mentions_state check.cpp:7358-7456, escapes_in_expr
   lower.cpp:5014, expr_may_fill 4759, guard_ok vir.cpp:1880, value_reads_memory encode.cpp:11130, list_derefs 27299], so no branch is needed
   for them. reads_heap needs no change: it is already "reads memory exactly when an operand does".
2. Proposed VIR: `Type::Kind::Seq` (appended; element in the existing `element` pointer; `Program::seq_of`, `is_seq`; `operator==` branch before
   `if (kind != Kind::Int) return true;` vir.h:163-185; `Type::str` "cerastes_seq(T)"); `LType::SeqInt` printed `Seq[Int]` (+ `type_name`'s trailing
   `return "Int"` becomes a throw); EIGHT Expr kinds `SeqEmpty, SeqOne, SeqLen, SeqAt, SeqCat, SeqTake, SeqDrop, SeqEq` (not one kind + operator:
   `kind` compares then distinguish operations for free and each exhaustive switch forces an arm); `!=` is `Unary Not` over `SeqEq`; `Binary Eq` of
   sequences stays refused [R check.cpp:7723]; Builder `seq_empty/one/len/at/concat/take/drop/eq`. No new Stmt, LExpr or LStmt kind in A1.
3. Compile-forced (exhaustive switch, -Werror [R CMakeLists.txt:29]): check.cpp:5601, 9338, lower.cpp:15960 (Expr::Kind); vir.cpp:13 (Type::Kind);
   emit.cpp:248 (LType). Silent traps needing an explicit branch: Type::operator== (T1), ltype lower.cpp:193 (T2; 23 callers), inv_dummy 6272 (T3), dummy_value 3381,
   fkey 14705, cell_suffix ~3470, use_cell_type 3525, element_range 5958, closed_expr 30825 (E4: add the kinds to the deny arm), pure_body_rules check.cpp:8565
   (E3: explicit allowed arm), type_name emit.cpp:246. check.cpp:5562 (`!value_type(e.type)`) already refuses any Seq-typed expression, and scalar_type/value_type
   refuse Seq parameters, results, locals, members, globals [R], so nothing reaches a method before A3; I leave them unchanged on purpose.
4. A3 work the survey found: the `is_int()`-guarded range facts at lower.cpp:31519/31556 (method formals/results), 32047, 34305, 34469-34510 silently skip a Seq
   formal; each needs item 4's implied requires/ensures.

## Questions for the orchestrator (defaults in the survey, section 7)
SeqLen's VIR type (size_t IntType, item 6 enforced by position in check.cpp [default] vs an "exact" flag); eight kinds vs one [eight]; `Type::str`
spelling; may I add one new `selftest_cases*.inc` with ~6 A1 cases (Type ==, str, builders, reads_heap, check refusal, lowering internal error)? [yes].

## What the survey does not claim
Section 3c/3d of the survey classify ~60 walkers from my `funcs.py` listing and 12 read in full; not every body was read line by line. The 8
compile-forced sites and the ~14 silent-trap sites were read. The auditor's fresh grep should reproduce `il-analyst/sw-small.txt` and `sw-big.txt`
(base `fff1fa2f` line numbers).

## Commit R, my lines (string/comment only; `git diff -U0 -- src/vir src/viper` shows exactly these 12)
vir.h:347 "(M4.5f3)" -> "(array values: M8)"; check.cpp:1516 "a value parameter or a second pointer parameter is M4.5f3" -> "... is M8, question 576";
check.cpp:2613, 2653, 6762, 6893, 6919 "array values are M4.5f3" -> "array values: M8" (messages); 6889 comment likewise; 7082 comment "is M4.5f3's" -> "is M8 (array values; ...)";
selftest_cases34.inc:1415, 36:2639, 37:73 comments -> M8 (array values). No self-test case compares any of these texts [R: grep of the five texts in src/viper
and src/driver/selftest.cpp finds only the three comments]. `grep -rn M4.5f3 src/vir src/viper` now empty.
Proof run: `flock build/m4.5f3/build.lock cmake --build build/cmake --target cerastes-vir-selftest` (built OK, 50 s; the shared build/cmake now holds my edits and the
edg-backend's uncommitted encode.cpp, but only the selftest target was built); `build/cerastes-vir-selftest build/m4.5f3/s1/il-analyst/r/selftest`:
"4332 lowering cases written ..., 1040 rejection cases checked, 0 problems"; `diff -rq build/m4.5f3/s1/base/selftest build/m4.5f3/s1/il-analyst/r/selftest` empty;
`scripts/format.sh --check`: 117 files conform. The rejection-text diff (rejtexts.py) is the edg-backend's proof step; the five reworded check.cpp messages are
backstop texts (unreached when the encoder refuses first) [I].

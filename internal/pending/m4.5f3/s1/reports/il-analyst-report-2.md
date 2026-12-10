# il-analyst report 2 (M4.5f3 session 1): Part A1, loud plumbing, behaviour-neutral

Outcome: A1 is built and the proof passes. Binaries frozen in `build/m4.5f3/s1/frozen/a1/` (cerastes, cerastes-fe, cerastes-fe.sh, cerastes-vir-selftest;
cerastes sha256 prefix 6831fb8fd043). Nothing committed. Nothing running. The working tree also holds Commit R (mine: 12 lines, the earlier report), the edg-backend's
`src/backend/encode.cpp` (14 string lines, Commit R) and the test-mutator's new tests; the binaries were built from that tree, so "regen identical" covers all of it.

## Proof (all [R], outputs in `build/m4.5f3/s1/a1/`)
1. `python3 scripts/regen_vpr.py --out build/m4.5f3/s1/a1/vpr -j 3 --cerastes build/m4.5f3/s1/frozen/a1/cerastes` (regen.log): "files expected 10096, written 9974, missing 122
   (128 s at -j 3)". The 122 = 61 tests x 2 modes are all **untracked new tests** of the test-mutator (26 in tests/annotations, 35 in tests/annotations/negative: `seq_*` the front end
   does not yet accept); `missing-tests.txt` lists them and a `git ls-files --error-unmatch` loop printed no TRACKED test among them.
2. `python3 scripts/vprdiff.py build/m4.5f3/s1/base/vpr build/m4.5f3/s1/a1/vpr` (vprdiff.log): "compared 9974 entries (9974 in both): 9974 identical, 0 differences; 0 allowed, 0 unexpected", exit 0.
3. VIR self-test: `build/cerastes-vir-selftest build/m4.5f3/s1/il-analyst/a1/selftest` (same binary as frozen): "4332 lowering cases written ..., 1060 rejection cases checked, 0 problems";
   `diff -rq build/m4.5f3/s1/base/selftest build/m4.5f3/s1/il-analyst/a1/selftest` empty (the 4332 lowering outputs byte-identical). Base was 1040 rejection cases: **20 new rejection cases** (all `seq_a1_*`,
   new file `src/viper/selftest_cases61.inc`: 8 kinds x {check refusal `rc`, raw-lowering internal error `ru`} = 16, plus `seq_a1_rej_eq_in_check`, `..._cond_arms_of_two_element_types`
   ("different types cerastes_seq(int) and cerastes_seq(long)": T1 and `str`), `..._integer_eq_of_sequences`, `..._parameter`) and **one new `check_sequence_plumbing()`** (seq_of interning, T1, str, refusal of
   bool/sequence/enum elements, each Builder function's kind/type/operand slots (operands only in a and b), reads_heap over a Deref in a or b, same_pure_expr fails closed, a builder refuses a non-sequence).
   `selftest_cases61.inc` is a new included file of the one TU `selftest.cpp`; it adds no TU, so `object_identity.py` has no TU constant to change (the grep of scripts/object_identity.py for "selftest" is empty).
4. `python3 scripts/rejections.py build/m4.5f3/s1/a1/rejections.txt --base build/m4.5f3/s1/base/rejections.txt --bin-dir build/m4.5f3/s1/frozen/a1 -j 3` (rejections.log): exit 1 only because of
   "MISMATCH with the header in 26 runs" for 26 runs of the **new untracked** `tests/annotations/negative/seq_*` tests (front end does not know `cerastes_seq` yet); `diff base a1`: 0 base lines
   removed or changed (`grep -c '^<'` = 0), 197 lines added, all of those 26 new tests (`added:` x26, no `removed:`/`changed:`). Tracked tests: no difference.
5. `scripts/format.sh --check`: "117 files conform"; selftest_cases61.inc (untracked, so not in format.sh's list) was formatted with the pinned clang-format by hand.
6. Build: `flock build/m4.5f3/build.lock cmake --build build/cmake` (-Werror clean).

`git diff --stat -- src/vir src/viper` (Commit R's 12 lines are in it): emit.cpp 6, selftest.cpp 4, selftest_cases34/36/37 2 each, check.cpp 55, lower.cpp 70, lowered.h 6, vir.cpp 135, vir.h 58, plus new selftest_cases61.inc 226 (11 files, +544 -22).

## What A1 built (matches the survey section 1; answers of record item 11)
- `Type::Kind::Seq` appended (vir.h), element in the existing `element`, `Program::seq_of` (throws `std::logic_error` unless the element is an integer, non-enum), `is_seq()`, `operator==` branch before
  `if (kind != Kind::Int) return true;` (T1), `Type::str` = `cerastes_seq(T)`. `LType::SeqInt` appended (lowered.h), `type_name` prints `Seq[Int]`.
- Eight kinds appended after `OldValue`: `SeqEmpty, SeqOne, SeqLen, SeqAt, SeqCat, SeqTake, SeqDrop, SeqEq`; operands only in `a`/`b`. Builder: `seq_empty, seq_one, seq_len, seq_at, seq_concat, seq_take, seq_drop, seq_eq`
  (each takes the site spelling `text`, stored in `c_text`; null or non-sequence operand: `std::logic_error`).
- `SeqLen`'s type is the `size_type` the caller passes (the reader passes `size_t`'s IntType); its positions are A3's check.

## The sites and the branch each got
| site | branch |
|---|---|
| vir.h `Type::operator==` (T1) | Seq branch (elements compared) before `kind != Int -> true` |
| vir.cpp:13 `Type::str` (exhaustive) | `case Kind::Seq` -> `cerastes_seq(T)` |
| vir.cpp `reads_heap` (E1) | no code (generic recursion over a,b,c,args); comment names the eight kinds; self-test `check_sequence_plumbing` pins it |
| vir.cpp `same_pure_expr` | default `false` kept (fail closed); comment; self-test pins "never equal" |
| lowered.h `LType` + emit.cpp `type_name` (T5; exhaustive switch) | `SeqInt` -> `Seq[Int]`; the trailing `return "Int"` replaced by `throw std::logic_error` |
| lower.cpp:193 `ltype` (T2; 23 callers) | `is_seq()` -> `SeqInt` first |
| lower.cpp `inv_dummy` (T3; 34 callers) | made non-static; `is_seq()` -> `internal_error("a sequence reached the default value of a guarded read before Part A3 ...")` |
| lower.cpp `dummy_value` (T4a) | not int/bool/ptr -> `internal_error` (covers Seq, Void, Array, Struct that used to deref a null `int_type`) |
| lower.cpp `fkey` (T4b) | `is_seq()` -> `"seq(" + fkey(element) + ")"` (a key; A3 needs it) |
| lower.cpp `cell_suffix` (T4c), `use_cell_type` (T4d) | `is_seq()` -> `internal_error` ("a sequence is never in memory", item 1) |
| lower.cpp `element_range` (T4e residue) | `is_seq()` -> `internal_error`, returns empty |
| lower.cpp:15960 `lower_node` (exhaustive) | eight arms -> `internal_error("a sequence expression reached lowering before Part A3 ...")`, returns a dummy `E` |
| lower.cpp `closed_expr` (E4) | the eight kinds added to the deny arm (message now reads "... `old`, side effect or sequence in X reached the prologue") |
| check.cpp:5601 `Checker::expr` (exhaustive) | eight arms -> `err(e.loc, "a sequence expression, whose rules are not built yet (record 0074 item 11: Part A3)")`; the node is not descended into |
| check.cpp:9338 sequence-point `expr` (exhaustive) | eight arms: operands a, b unsequenced siblings (like a non-lazy `Binary`) |
| check.cpp `pure_body_rules` (E3) | eight kinds listed as an explicit admitted arm (`break`); walk continues |
| check.cpp `scalar_type`/`value_type`/5562 gate, 2616, 2662, 531, 889, 4828 | **deliberately unchanged**: they refuse a Seq-typed parameter/result/local/member/global/expression ("not a bool, an integer type or a pointer to one", "an expression of an unsupported type"); `seq_a1_rej_parameter` pins one |
| check.cpp `Binary Eq/Ne` (7723) | unchanged: refuses two sequences ("equality operands have types cerastes_seq(int) and cerastes_seq(int)"); `seq_a1_rej_integer_eq_of_sequences` pins it |
| generic walkers (survey 3c: ~60 functions) and the default-arm "not this shape" answers (survey 3b) | no edit (operands in a/b only) |
| Stmt sites S1 to S3 (survey 4), `LExpr`/`LStmt` | no edit: no new Stmt, LExpr or LStmt kind in A1 |

Compile-forced sites that needed an arm: exactly the five of survey section 0 point 2 (check.cpp x2, lower_node, Type::str, type_name); the build said nothing else, so the survey's list of exhaustive switches was complete.

## For the orchestrator
- The edg-backend's encoder sites over VIR kinds (survey section 5: value_reads_memory, list_derefs_stmt, forall_body_ok, ...): none needs an A1 change; all are generic recursions or allow lists that refuse (a sequence in a
  quantifier body is refused by `forall_body_ok`, correct).
- A3 work noted: the `is_int()`-guarded range facts at lower.cpp (method formals/results, `pf_` formals, `hva_`/`hvq_` keys: survey T4f) silently skip a Seq formal; each needs item 4's implied requires/ensures.
- `seq_a1_rej_parameter` etc. are cases that A3 will retire or change (they pin today's refusal); the A3 owner (me) lists each in its report.

# test-mutator-H, report 4 (after re-read Z3), New York time as of writing: see the file's date

Drafts of set c7 ready; to run again on asm7 (`B=asm7 EXTRA_FILES=tests/annotations/seq_class_construct.cpp test-mutator-H/runs.sh c7`, after copying
drafts/c7/tests into test-mutator-H/tree/tests).
- New negative/reject_empty_braces_behind_a_less_than_in_arguments.cpp: rej L26..30.  Whole file VERIFIED on asm6; both compilers, -O0 and -O2,
  return 1 2 7 2 8 against the verified 4 1 0 1 4.
- empty_braces_that_hide_no_type.cpp: `cerastes::seq<int>{}` and `cerastes::seq<std::vector<std::vector<int>>::size_type>{}` in `check`s (verified
  on asm6, native 0); its twin: error postcondition L17..21, error check L22.  No seq of a seq exists (the element is an integer type).
- Not rowed: point (1)'s `[[a]] (T){}` (on asm5 the constant's place already refused it, re-read Z3 should-fix 1: left to the self-test) and
  `typeof` (both compilers reject `typeof` with -std=c++20, so no program shows a difference).

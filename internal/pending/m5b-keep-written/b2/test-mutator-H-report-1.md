# test-mutator-H, report 1 (part 1), 16:08 New York

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2; D = S/drafts/c7/tests/scalar

## Rows
- New `D/negative/reject_empty_braces_behind_a_comparison.cpp`: rej unsupported_expression L27..33, frontend-warning deprecated_string_conv L33.
  Rows: subscript and `typename`; behind a call; `sizeof`; a macro; a digraph pair; two arguments; the split without `std::string`.
  Premise: each road as a program, and the whole file, VERIFIED on asm4 (the file on p3base too); g++-16 and clang++-21, -O0 and -O2,
  give 2 where 1 was verified (split: g++ 1, clang++ 2).  The B-2 rows need a variable in front of the first `<` (`id(x) < 5`): with `id(1)` asm4
  already refused them.
- `D/empty_braces_that_hide_no_type.cpp` (accepted): with `<string>`, `int* pointer{}`, `const char* iterator{}`, `Count size_type{}`,
  `int value_type{}`, and the program's own `struct iterator` as `iterator i = {}`.  p3base: verified; native: 0.  asm4 refuses `pointer` and
  `iterator` (rule (4) is newer): holds from asm5 on, unmeasured there.
- `D/negative/empty_braces_that_hide_no_type_wrong.cpp`: error postcondition L15..19 (p3base).
- `D/negative/reject_empty_braces_of_a_library_alias.cpp`: refused row `iterator i = iterator{};` over the program's own structure, comment says
  it is refused though right: rej unsupported_expression L12,14 (asm4).  p3base verifies it; native 0, as claimed.

## Owed (part 2, on word that S/frozen/asm5 exists)
Every draft set through the runner, the drafts' self-test classes, `--check-headers`, predicted lines, COMMITS.md final.  Counsel: 0 of 1.

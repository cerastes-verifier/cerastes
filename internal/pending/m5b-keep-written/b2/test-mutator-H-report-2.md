# test-mutator-H, report 2 (part 2, first line: set c7), 16:30 New York

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2; H = S/test-mutator-H

Set c7 on S/frozen/asm5 (H/asm5-c7.log): 85 passed, **1 failed**: S/drafts/c7/tests/scalar/empty_braces_that_hide_no_type.cpp, L29
`auto behind_a_trailing_alias() -> Nil {}`, refused `unsupported_expression` (the scan's only error in the file).  asm4 accepted it.
Cause: asm5 asks the name before its surroundings, and `Nil` (L17 `using Nil = void;`) is also the function-local `using Nil = decltype(0);` (L98):
that is C7 (v) (2) as committed, so the refusal is right and the row is wrong.  Not mended.
Way out tried on a scratch copy (H/premise/hide_no_type_without_the_local_alias.cpp): remove `of_a_computed_alias_of_the_same_name` with its
comment and its term in `main`: asm5 verifies (16 functions), g++-16 and clang++-21 exit 0.  No expect line changes.
Everything else of c7 is as predicted on asm5, my new rows included (comparison L27..33, wrong twin L15..19, library alias L12,14).

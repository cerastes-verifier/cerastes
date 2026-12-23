# test-mutator-b, M4.7 session 5, report 1 (steps 1 and 2)

S = $W/build/m4.7/s5; B = S/test-mutator-b. [R] = run or read this session; [I] = inferred. Nothing under $W/tests/ or $W/doc/ was written.

## Outcome
Both steps are ready in scratch, waiting for your word on the merge.

### 1. The slow test (ready)
File: B/slow/fnptr_str_declared_only_weaker.c -> tests/memory/negative/ (replaces it). Its expect line is unchanged, `error function-type:postcondition @ L21`.
- Change: the type and `elsewhere` take ONE string parameter, not two; the call is `f(x)`; the `// Pins:` line says why (diff: `diff B/slow/orig.c B/slow/fnptr_str_declared_only_weaker.c`).
- Time, frozen/m1, through memrun, other runs on the machine [R]: before, c23 131.8 s; after, c23 6.8 s, c++20 6.7 s.
- The row it pins is the one that fails, before (two strings) and after [R]: `...c:21: error: function-type: \`elsewhere\` does not satisfy \`compare_fn\`: [postcondition] the postcondition of \`compare_fn\` may not hold`, note at L11 "this is the postcondition". Same text, same lines.
- It fails for that reason only: the same one-string file with `0 <= r && r <= 1` put back on `elsewhere` verifies (7.2 s, c23; B/slow/one_string_positive.c) [R].
- Its twin tests/memory/fnptr_str_declared_only.c is NOT changed (two strings) and still passes: 11.8 s c23, 12.6 s c++20 [R].
- What the time was: the FAILING proof of the conversion method with two string parameters (100 to 130 s; the same file without the literal, or without the call, is still 102 s). The passing one takes 12 s [R].

### 2. The page's examples (written; verdicts are predictions until Part R's build)
B/doc/memory/ -> doc/modules/ROOT/examples/memory/:
- function_pointer_table.c: `verified`, `native-ok`, c23 and c++20. Tags `table`, `call`, `forall`, `fill`, `result`.
  `steps[] = {add_one, twice}` (const), `apply` calls `steps[op](x)`; `all_set` and `run_one` (requires the quantifier); `run_filled` fills `table[i] = steps[i % 2]` under the invariant and calls `run_one`; `pick` returns a callback, `main` calls all three.
- function_pointer_table_error.c: `error null-dereference @ L32` (`steps[] = {add_one, NULL, twice}`, `0 <= op && op < 3`).
  Message for the page, PREDICTED from the member form's text [I]:
      function_pointer_table_error.c:32: error: null-dereference: calls `steps[op]`, which may be null
      function_pointer_table_error.c:32: note: a call through a function pointer needs it to be non-null
  I will replace it with the real output at the first run.
- Checked now [R]: both compile with gcc-16 and clang-21, C23 and C++20, -Wall -Wextra -Werror; on frozen/m1 the only diagnostics are the "not built yet" ones of arrays, ranges, quantifiers over them and results.
- The page text itself is not mine; the includes would be `include::example$memory/function_pointer_table.c[tag=...]`.

## Decisions
None blocking. One choice you may change: the slow test's twin now differs from it in two things (one string against two, and the ensures). I kept the twin so that a two-string declared-only implementer stays pinned as accepted. The alternative is to shorten the twin to one string too (B/slow/one_string_positive.c), which loses that.

## For your information
A WRONG program with two string parameters on an implementer takes about two minutes for its one error here, and hit the 300 s limit once on a loaded machine (fail closed: a time limit, never `verified`). Record 0075's two-strings limit [I]; a line in the notes if it is not there for the failing side.

## Runs
10 single-file Silicon runs through memrun, at most 3 at a time; native compiles; 4 front-end rejections. No runner, no build, no process of mine left [R].

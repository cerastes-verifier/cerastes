# il-analyst-4, report 1 (M5b keep-written, half A, a1): the last pass on kw-snap-4 = 5c4f87e028

## Outcome
No unsound finding. No computed value holds a field, none holds both an expression and a field, the gate of C1/C3 is
empty (but the 3 files of the tool's `"\xe9z"` artefact), and Audit M's F2 and F3 are closed [run].

## For the orchestrator
1. **kw-snap-4 does not hold 0036 to 0039 or 0045** [run: `__builtin_memcmp("c","a",1)` still folds to 2]. `tables/ti.md` and
   `tv3.md` are of this snapshot; what the later merges change is not measured.
2. **Item 5: the implementer's claim does not hold in cerastes's configuration.** `PARENS_IN_IL` is FALSE
   (`targ_def.h` 4754; `cmake/EdgFrontEnd.cmake` does not set it), so 0044's line for parentheses (`expr.c`, the
   `need_expr_for_constant` branch) is not reached: **no `eok_parens` node exists** (0 in all 17,344 runs; probes
   `tmp/q1.c`, `q2.cpp`: `(B)`, `((B))`, `#define MB (B)` give the same trees as `B`, at the pin too). No verified test
   loses anything; none writes a parenthesized enumerator (a `while (RED);` is statement syntax). `encode.cpp` names
   `eok_parens` at 23098 and 23176 and `annotation_checks.cpp` at 1150: never met.
3. Note, no computed value in it: in a C block-scope bound `int a[(B)]` and `int a[__real__ B]` the `bound_constant` is B's
   **definition** itself (value 1 as the definition has it), where M5 lists `__real` among the forms that hold 0. The
   value is B's either way; record 0084's M5 is wider than the front end there.
4. T-I and T-V need no change of rule.

## Item 1 (the open probes) [run; `tools/dump.py`, `genpos.py`, `tv2.py` on `tmp/probes.list`]
- F2: no value on any `__generic` result (`t20`, `t24`, `t25`), C block-scope bounds included.
- F3: an `enk_c11_generic` node at every `_Generic` of `t26` (22 of 22), `t27`, `t29`, `t30`, `t31`, `t33`, `t34`, `t35`; no
  node names a definition where the text holds more than the name; `E04 = _Generic(...)` holds no field.
- `p18.{c,cpp}`: the user's `"hello"`/`"world"` hold value 1, the message and attribute strings are apart and hold none;
  `p17.cpp` and `udl.cpp` (`""`, `"abc"_s` beside `<string_view>`): value 1. `p7.cpp`: every literal operand holds 1.

## Item 2 (T-V) `tables/tv3.md`
17,344 runs. Gate totals equal tv2 clause by clause; D check 0 (13 nodes in macro positions are the name itself); M4 0;
templates: `ta.py` over 527 C++ runs, no `TA` line. Only differences from tv2: the string fix (+1 in 12 runs).

## Item 3 (T-I) `tables/ti.md` (replaced)
24,322 runs: 19,906 the same; 366 refused by both, **same exit and output in all 366**; 4,050 differ, all by four causes:
message/attribute strings unshared (3,950), the same for block-scope `static_assert` (61), converted constants no longer
merged (25 libc++-including runs), kept expressions (14, all negative tests). Over the own files of every run: no constant
position gone, no expression lost, no node gone. No file differs for `_Generic`.

## Item 4 (T-W) `tables/tw.md`, second pass added
Rows 21, 22, 23, 27, 29, 37: same rules (the `""` of 22 and 23 now holds 1). No row has `_Generic`. Question 2013's
`h1.c`, `h2.c`, `g2.c` (and the rest of `orch/f3/`): the constant keeps `_Generic` (`__builtin_choose_expr` in `g9`), is
no definition, so `expr()`'s `default:` (`encode.cpp` about 23947) refuses `unsupported_expression`. This rests on 0044:
`is_enumerator` (51333) is read before the expression. At the pin all three hold B's (A's) definition, no node.

## Limits
T-V does not model readers or `reject_bounds`. T-W names rules from the IL; no prover run. T-I was run in two parts (the
job count lowered from 6 to 4 when the load passed 24); the parts cover each run once (24,322 distinct path and mode).
Counsel calls: none.

## Files
`tables/{tv3,ti,tw}.md`; `il-analyst-4/`: `s4/out/cerastes-fe` (+ `build.sh`; build trees deleted), `tools/`, `tv3all.tsv`,
`tv3.sum.txt`, `ta.tsv`, `ti4.tsv`, `ti-causes.tsv`, `ti-diffs/`, `tw/`, `tmp/` (probes). Nothing of mine is running.

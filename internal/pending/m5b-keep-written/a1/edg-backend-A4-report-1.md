# edg-backend-A4, report 1: bug 0044, the amend of commit 2, bug 0045, the merges, the final tip

## Outcome [all run unless marked]
Final tip of `cerastes-keep-written` (F): **59dcfb6e98**. Nothing pushed, no trailers. All six suites, edg_x86_64 and
edg_x86_64_cp (preset linux-gcc-debug, lane run `six-fin`): every difference from the expectations is one the base run has too:
`coroutines/pr106188`, `torture/lambda-04-templ-parm`, `torture/pr115905`, `gnats/21769`, `cwg2881` (both configurations) and
`cwg1835` (edg_x86_64). No new failure. `cerastes-fe` built on it: lane `out/m-fin/cerastes-fe` (stock `build/m-fin/bin`), 30
warnings, the same count as the pin's own build (upstream macro.c, lexical.c). Label in S/tools/BUILDS.md.

| commit | hash |
|---|---|
| (merge 0035) | af87a2a638 |
| commit 2, the field (amended) | a8fafbf1ee |
| the event (remade) | 8f77e97627 |
| merges 0036, 0037, 0038 | 6c15c3f392, 59ad5a21d7, 6510791d68 |
| merge 0039 (+ GH-pp-events-attributes line 53, + fork test GH-using-enum-attribute-registered) | 3f2897e5ce |
| merge 0044 | 65975fd99e |
| merge 0045 (+ fork test GH-pp-events-pop-macro-c) = tip | 59dcfb6e98 |
Branches (kept, worktrees removed): 0036 9e8bb66e3a, 0037 c16e22601a, 0038 dcbb4a95ba, 0039 7f1982a3cb, 0044 d864b360cc,
0045 5cc08e6f5c. The bug files' @F44@/@F45@ are d864b360cc and 5cc08e6f5c (the orchestrator's).

## (I) 0044
Cause as the bug file says; wider: upstream also loses `__extension__ B`, `+B` (C) and `(0, B)`, in array bounds
and bit-field widths too. Fix: the constructs that attach an expression clear `is_named_constant_definition` (`_Generic`,
`__builtin_choose_expr`, `__extension__`, parentheses, `?:`, a folded builtin call), folding.c clears it at the end of
unary_operation/binary_operation, and constant_is_shareable refuses a copy that carries an expression of its own. Two `cppbe` tests:
FAIL(REGEX) on 6c9d69db9f (8 of 9, 9 of 10 lines unmatched), PASS fixed. `changes` suite: 0 differences. `__real__ B` on a real
operand hands on the operand with no node: not an expression lost, and the note no longer claims it.
Only cpfe-cp (PARENS_IN_IL) prints `((B))` now for `(B)` over an enumerator; ours has PARENS_IN_IL 0 (Re-read M2).

## (II) commit 2
As drafted by A3 (A1) plus: the string of a literal operator's call is marked, also for a literal operator template with a
class-type parameter (both arg_op uses, M2's N-a), `__generic` (F2), N1, N2 (M9 compared at: decl_inits.c whole-array string;
expr.c reflection constant, non-constant dimension, constant scan of a string, whole-array compound literal, Microsoft case
label; exprutil.c class selector temporary, temporary address; overload.c class bitwise copy, class-type template argument;
il.c template_arg_operand_constant. Not compared: the interpreter's result in expr.c's synthesized call, enable_if argument values
(never stored), read-only pointers), N3, docs (A2, N4/N5, `__generic` leaves no trace), S2 tests (4 new: generic,
literal-operator, sinks, sinks-c; plus A3's two string-pool tests, now recorded; two of its strings shortened: the IL display
truncates a long string and the regex could not match). Event commit: P2's sentence.

## 0045
pop_macro restored neither the position nor, after `#undef`, the DEFINITION: upstream expands the redefinition
(`#define M 1, push, #define M 2, #undef M, pop` -> M is 2; GCC: 1). Both fixed; worth a line in the bug file's summary.
`changes` suite clean.

## 0036
Its `changes` and `imported` suites against 6c9d69db9f: no difference beyond the base's three coroutine tests.

## For the coordinator
- S1 of Re-read M2 stays open (not mine): arms of `__generic` that are no constant operands keep their marks; refuse the keyword
  (half B) or do not enter it (fork). The ext_intf text says a reader that must see selections has to refuse it.
- Not run: the other ten configurations, any prover, `cerastes verify`, the M5-less build at the new sites (M9's bite).
- Harness pitfall: cmp_run.py takes the run's filters as suite names, so `cmp.txt` of a filtered run compares nothing
  (suite-changes.log is the evidence there).
- Lane leftovers, mine, safe to delete: build/{m44,m45,m-a4,m-a5}, out/{m-a4,m-a5}, cbuild/{m-a4}, runs/, queue*.sh, *.bundle.
  Keep build/m-fin and out/m-fin. kw-snap-1..4 are still in C (go when the audits are done). My kw-a4-* temp refs are deleted.
  Old tips if needed: a0ccf7ea1a (before the amend), c5dabeab2f (before S2), in the reflog of F's HEAD.
- Counsel calls: none.

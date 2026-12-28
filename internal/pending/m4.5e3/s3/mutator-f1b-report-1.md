# mutator-f1b report 1: T-F, the drafts of F1b, A2 and the owed overflow tests (base0 = 4bec32d516's source; nothing written into tests/)

M = S/mutator-f1b. Drafts: M/drafts/ (positives) and M/drafts/negative/; `// twin:` lines already name tests/memory/<file>.

## 1. T-F (S/t-f.md)
Nothing outside the approved list: forall_struct_reject_code.c L22/L30 (seen on base0, both modes), fqm_rej_check, fqm_rej_loop_invariant.
The five old_loop_forall_reject_* print A2's text: same tag and line. No question for the owner.

## 2 to 4. The drafts and their pre-registered rows
F1b (19 files, cap 20):
| file (forall_struct_ omitted) | expected |
|---|---|
| loop_fill, loop_search, loop_leaves, loop_cell_and_range, check_writes, check_code, check_alias | verified, native-ok |
| negative/loop_fill_wrong | invariant-entry L37; invariant-preserved L50; uninitialized + invariant-preserved L63 |
| negative/loop_touch_wrong (root, second pointer, callee, structure copy) | invariant-preserved L34, L47, L61, L74 |
| negative/loop_unframed (no atom; framed first and not later; sibling leaf; one below the range) | permission L31, L44, L57, L70 |
| negative/loop_outside | permission + out-of-bounds L25 |
| negative/loop_search_wrong | invariant-preserved L30, L47 |
| negative/loop_leaves_wrong (guard, two classes, nested, global) | invariant-preserved L64, L78, L91, L104 |
| negative/loop_cell_and_range_wrong | permission L25 |
| negative/check_wrong | check L31; out-of-bounds L39; permission L48; uninitialized L59; permission L71 |
| negative/check_guard_false_alarm (pin) | uninitialized L26 |
| negative/check_code_wrong | check L25; invariant-entry L33 |
| negative/check_alias_wrong | uninitialized L29; permission L44 |
| negative/loop_reject_heap (pin: heap structure, q = p, owns(*p) only) | rej unsupported_expression L32, L47, L61 |

A2 (4 files, cap 8):
| negative and positive | expected |
|---|---|
| old_loop | verified, native-ok |
| negative/old_loop_wrong (writes y; second pointer; copy; claims x; written before the loop) | invariant-preserved L33, L47, L61, L75; invariant-entry L89 |
| negative/old_loop_reject (pointer leaf; p[k+1]; p[0]; p->y) | rej unsupported_annotation L47, L60, L73, L86 |
| negative/old_loop_reject_roots (parameter assigned; local array) | rej unsupported_expression L17, L22 (lines in the pure bodies) |

Item 4 (owed by session 2, outside the caps): forall_quotient.c (verified) and negative/forall_quotient_overflow.c (overflow L32 members,
L41 scalar). Both RUN on base0 in both modes, exactly as written, about 9 s. They can land at BASE-READY.

The F1b and A2 tables replace nothing: at landing, negative/forall_struct_reject_code.c goes (its two functions are check_code.c).

## For the orchestrator (all fail closed; no soundness finding)
1. Phase-2 ruling 1 / question 1981's "natural program" `owns(*p) && owns_range(p + 1, n - 1)` is REFUSED today ("a range beside a cell atom
   of its parameter": record 0060 item 1), in loops and contracts alike. The only legal form found is a second parameter, `q == p && owns(*q)
   && owns_range(p + 1, n - 1)` (verifies on base0 without the quantifier): loop_cell_and_range.c uses it. il-analyst-v's case pair and
   il-analyst-l's cell-place branch need the same form. "Of another structure type" for the twin cannot be written: the twin drops the atom.
2. There is no heap array of structures: a counted allocation is refused at the malloc/calloc. check_alias uses one heap structure and q = p;
   the loop pin is the pointer-variable refusal.
3. A twin on `k + 1 < m` in a body draws a signed-overflow error at the requires; the drafts use `k < m - 1`.

## Uncertain pre-registrations (correct once by question 160 if the built tool differs, after reading why)
- old_loop_reject_roots: whether the assigned parameter draws a second row from another pass.
- loop_reject_heap: which stage speaks (encoder's text expected, unsupported_expression).
- cell_and_range and its twin: depend on the cell place being built (ruling 1).
- check_wrong `past` (out-of-bounds alone) and loop_outside (two rows) mirror the scalar tests; not measured with leaves.

## Run, and not run
- base0, both modes, hook silicon_timeout: all 23 F1b/A2 drafts rejected (M/base0-rejections.txt): the member-read text for F1b (A2's files
  also print the old-shape text). No front-end warning in any draft.
- Positives and quotient files: native compile clean (clang-21, gcc-16, both languages, -Wall -Wextra -Werror).
- Copies with the quantified conjuncts removed (M/probe/plain_*): no encoder refusal; positives' only errors are the facts the quantifier gives.
- Scalar analogues (M/probe/analog.c): invariant-entry alone, permission alone (later, below), preserved alone, permission past a range: as predicted.
- Header parse (M/headers.py): all 25 parse; every positive is named by an error twin. M/check_lines.py: every expected line is a marked line.
- NOT run: no F1b or A2 row on any prover (not built), no timing, no mutation lane, no --check-headers in the tree.
- No counsel call. No process of mine left.
- Deviations: some Bash calls did `cd` into M/probe (the common briefing forbids cd; the shell's cwd resets per call); two small helper
  scripts and their output went to the session scratchpad under /tmp.

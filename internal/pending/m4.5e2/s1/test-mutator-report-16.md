# test-mutator report 16 (Task 16: audit round B), M4.5e2 session 1, 2026-12-02
Nothing of Task 16 has been run. Every row is registered below; the files run on the recomposed joined build you name. Checked now: `--check-headers tests/memory`: 3421 of 3421 ok, 0 orphan golden files; the four positives (values, seq_call, struct, cpp_lvalue) `clang -std=c23` / `clang++ -std=c++20` `-Wall -Wextra -Werror -fsyntax-only` clean (the Mac's clang). One measurement was made, not a test run: `cerastes verify` of the auditor's rej2.c on lane edg (e2-jb1, both modes, 0.02 s each): `bp++` at L31 is `cerastes-unsupported_expression` ("an element of a pointer to a structure with an owning or ref_to_uninit member, at any depth (M4.8, decision 0064 item 2)"); the two `pure` bodies draw `pure_function` (not pinned); `ap += 1` over a structure with an ARRAY member is accepted (no row).

## (1) Finding 1: two files rewritten to fail once (question 160 for ptr_arith_add_null.c; audit finding 1 for the loop)
- negative/ptr_step_owning_loop.c: the loop invariant is now `0 <= i && i <= n && p != NULL` (one line, no line moved); the `null-dereference @ L21` row dropped; rows: `leak @ L21` only. Risk the run decides: the step `p++` must preserve `p != NULL`, otherwise `invariant-preserved` appears.
- negative/ptr_arith_add_null.c (tracked, Commit 2; a new file of this session): `CERASTES_REQUIRES(cerastes_live(p))` added on the function, the `lifetime @ L11` row dropped (the added line replaces the dropped header line: `null-dereference @ L11` stays at L11). Pins updated. Risk: `cerastes_live(p)` may not exclude null for the null row, or may not give liveness for p + 1; the run decides.
Both listed as question-160 / audit corrections of new files; no existing test touched.

## (2) Finding 5's tests: 12 new files (Part B's cap was 24 ptr_step_* files; now 36, 12 over)
| File | Modes | Rows |
|---|---|---|
| (a) negative/ptr_step_reject_strict_marked.c | c23, c++20, `verify-options: --strict-init` | `rejected cerastes-uninit_ref_initialized` @ L23 (`gq++`, marked global), L30 (`t->q += 1`), L37 (`int *w = t->q--;`) |
| (b) tests/memory/ptr_step_values.c | c23, c++20 | `verified`, `native-ok` (the auditor's v_values.c, 18 functions) |
| (b) negative/ptr_step_values_wrong.c | c23, c++20 | 18 `postcondition` rows, one per function, at its return line (L40 49 58 67 76 85 95 105 115 125 136 148 158 167 178 188 199 209); the program is v_values_wrong.c |
| (c) negative/ptr_step_loop_relation_wrong.c | c23, c++20 | `check @ L24` (`CERASTES_CHECK(q == &a[n - 1])` after the loop, n in 1..3), `invariant-entry @ L36` (`q == &a[i + 1]`), `invariant-preserved @ L53` (`q == a`); the two invariant rows are my registration of where those categories are reported, not measured |
| (d) tests/memory/ptr_step_seq_call.c | c23, c++20 | `verified`, `native-ok`: the call hoisted out of the update (`int s = setp(pp, &a[1]); *pp += s;`) in six forms; NOT probed in that form |
| (d) negative/ptr_step_seq_call_wrong.c | c23, c++20 | six `unsequenced` rows at L52, L61, L70, L80, L89, L97 (seq2.c k1 to k6); the callee `setp` has `cerastes_live(q)` added so its own store draws no `lifetime` row (the probe's setp drew one at its store); k7 is not included (it verified) |
| (e) tests/memory/ptr_step_cpp_lvalue.cpp | c++20 | `verified`, `native-ok` (f5, f6, f7) |
| (e) negative/ptr_step_cpp_lvalue_wrong.cpp | c++20 | `postcondition` @ L16, L25, L34 (w5 to w7) |
| (e) negative/ptr_step_reject_cpp_lvalue.cpp | c++20 | `rejected cerastes-unsupported_expression` @ L18 `++(++p)`, L27 `(p += 1) += 1`, L36 `(++p)++`, L46 `++p = q`, L56 `++(++*pp)`, L65 `(p += 1)++` |
| (f) tests/memory/ptr_step_struct.c | c23, c++20 | `verified`, `native-ok` (sp_step's `ok`, and a one-past step back, not probed) |
| (f) negative/ptr_step_struct_wrong.c | c23, c++20 | `postcondition @ L20` (return of `step_wrong`), `out-of-bounds @ L27` (`p += 3` over two elements) |
| (f) negative/ptr_step_reject_operands.c | c23, c++20 | `rejected cerastes-unsupported_expression` at `bp++` (structure with an owning member; measured) and at `p += e` (enum operand; the auditor's enum_op.c L17) |
Over the cap: all 12 are beyond Part B's 24; the heaviest to run is ptr_step_values.c and its twin (18 functions each, about 13 s per mode in the auditor's runs, so about 25 to 30 s for the pair of modes plus native-ok). The cheap ones (the three rejection files, 0.1 s) cost nothing. If a cut is wanted, the order I would cut in: the values pair last (it holds finding 5 (b)), the seq_call pair and the struct pair before it.
Not covered: the auditor's t6 forms, k7, `ap += 1` (accepted, correct), the cell rows twins (c_cells_neg.c): not in your list.

## (3) Finding 3's must-fail pins: HELD, as told (o_alias2.c x5 `permission`, x9 `invalid-free`, x10 `leak` with o_alias.c x2 to x4 as the positive).

## (4) The message change of the bound row ("forms `p + i` before the start or beyond one past the end of the object `p` points into")
- No `expect:` line anywhere holds message text, and no doc example console block quotes it.
- Prose quotations of the old text, which the new text makes stale: doc/modules/ROOT/pages/error-messages.adoc line 757 and pages/memory.adoc line 1319 (both quote "forms `p + i` beyond one past the end of the object `p` points into").
- Comments in my tests (Pins lines, no effect on a row): tests/memory/negative/ptr_arith_add_bounds.c line 8 and negative/ptr_step_struct_wrong.c line 5.
- Not mine, for the lint owner: scripts/testdata/*.vpr.map fixtures (part_e, part_w; five or more of them) hold `forms `&a[1]` beyond one past the end of `a``-style texts for `&a[i]` forms, and two entries from tests/memory/negative/ptr_arith_diff_two_objects.c (L13: `&a[1]`, `&b[1]`); if the new text reaches `&a[i]` forms (not only `p + i` and `p - i`), those maps change.

## State
Held: Task 16 (3). Next: run Task 16's 12 files and the two rewritten files when you name the build.

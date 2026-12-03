# Audit round B: M4.5e2 Part B (pointer updates), snapshot refs/tmp/e2-jb1 (f91ade1045)

(Saved by the orchestrator from the auditor's final message, 2026-12-02 ~21:20 UTC; the auditor's probe sources are in
build/m4.5e2/audit-B/, copied from its scratchpad.)

**Summary.** No blocking finding. No wrong program verified in any probe. No internal errors except question 343's
known exit 3; no rejected form was accepted. 5 should-fix findings and 6 notes.

**How it worked.** Read the diffs named in the brief against the detached audit worktree; ran everything in lane
`~/cerastes-e1e2/audit`, built at e2-jb1, at the capped quota of 4 jobs, one runner at a time (slowest probe 13 s).
Probe sources in the lane at `build/audit-B/` (outputs and kept `.vpr`/`.map` in `build/audit-B/out/`); copies (43
probe files, `run1.sh`, the Flips P checker `fpcheck.py`, `session/` copies of the session's two edited tests) in
build/m4.5e2/audit-B/. Every probe ran in both modes unless marked.

## Verdicts

1. **Trap 6: holds.** By reading: every update is built as one of four kinds: at statement level
   `expression_statement` (encode.cpp 25139-25171) builds `Store` or `Assign`; as a value `assignment_value`
   (24649-24660) builds `StoreE` or `AssignE`; the Builders reach these through `compound_value` (vir.cpp 1660-1674);
   `scan_assigned_expr` and `scan_assigned` (vir.cpp 451-544) walk `a`, `b`, `c` and `args` of every expression and
   statement. By running (s1_strict.c, `--strict-init`): a stepped marked parameter is refused at the call that passes
   it on, in all ten forms (postfix and prefix as values, `(p += 0)`, `p -= 0`, `(void)p++`, `if (p++ != NULL)`, a
   comma, `*p++ = 0`, a `for` step, `init(p++)`). Through its address (a `Store` the scan does not see): strict mode
   still refuses it (the parameter's address is taken, t6_strict.c L15); lowering is not fooled (t6_taken.c t1-t4 each
   claim the formal's element after `(*pp)++`, with and without a loop, and the older `*pp = &p[1]`: every one fails
   `postcondition`), although none of the four `fn_.assigned_params` sites (lower.cpp 20464, 20505, 21136, 21556)
   tests `address_taken`. Stepped by name in a loop function: loop.c l7 and c_cells_neg.c n10 fail. Marked local,
   global and member: each refused at the update (s1_strict.c L125/L134; s2_strict.c L20/L27/L34).
2. **Owner write paths: holds, with findings 2 and 3.** Every named step reports at the step line: `leak` for a local
   (o_owner.c L24, L36), an address-taken local by name and through an alias, as a statement and as a value (L48, L61,
   L74), a local structure's member as a value (L88), a global as a value (L126), a `static` local (L139), `main`'s
   owning global and owning local (main_g.c L14, main_l.c L13); `permission` for an owning member reached through a
   pointer, from `leaf_value_rule`: `p->q++` as a value and `p->q += 1` (o_owner.c L97, L106), `p->b.q++` (L114),
   `(*pp)->q++` (L149), the session's ptr_step_owning_member.c (L17). `p += 0` on an owner verifies (o13), correct. A
   callee that steps the caller's owner through `int **`: a later `return` reports `leak` (o_callee.c L28), a later
   `free` `invalid-free` (L39), `clear(&p)` `leak` (L50). A plain local holding a `malloc` result, stepped: every
   hand-off reported (o_holder.c: owning result L16, `free` L26, store into an owner L37, an `owns_block` callee L49,
   an `ensures owns_block(r)` return L61); stepping back then freeing verifies (h6). An owning local stepped in a loop:
   `leak` and `null-dereference` at the step. Arrays of owning pointers, arrays of structures with owning members and
   ranges over them: rejected (o_array.c).
3. **Values: holds.** v_values.c (18 functions, both modes) verifies: postfix old value, prefix new, on a local, a
   cell, a member, a member through a pointer, `ps[i++]++` with a side-effecting index, a global; `*p++` three times;
   a step to one past the end and back; `-= u`/`+= u` with an unsigned `u`; `+= b` with a `bool` `b`. Its off-by-one
   twin (v_values_wrong.c) fails all 18. C++ lvalue forms accepted and correct: `*++p = 7`, `(p += 1)[1] = 9`,
   `*(p += 2)` (cpp_lvalue2.cpp; wrong twins w5-w7 fail); rejected ("an assignment to anything but a local
   variable"): `++(++p)`, `(p += 1) += 1`, `(++p)++`, `++p = q`, `++(++*pp)`, `(p += 1)++`, `int *&rp = ++p`, `&++p`.
   `sizeof(p++)` and C++ `noexcept(p++)` rejected (`side_effect_not_evaluated`); `_Generic` rejected; `decltype(p++)`
   correct (eval_cpp2.cpp); `f && p++`, `f ? p++ : p--`, `while (*p++ != 0)` verify and their twins fail (eval2*.c); a
   do-while condition, a `for` step and `switch (*p++)` verify and their twins fail (ctl*.c).
4. **Cell rows: holds.** Row order (v_values.c.c23.vpr `f_cell_post__7`): the cell read (null, permission, flag),
   snapshotted to `t__3` before the write; `null-dereference` "adds to `*pp`"; `lifetime`; the bound row; then the
   new value's well-formedness (trap 9); the cell's null and write-permission rows; the write. Twins (c_cells_neg.c),
   one error each: null `*pp` `null-dereference` (L14); unowned cell `permission` (L20); dangling `lifetime` (L31);
   `s.p += 2` `out-of-bounds` (L41); `ps[0]--` `out-of-bounds` (L49); address-taken `q += 3` `out-of-bounds` (L59);
   `++*pp` past the end `out-of-bounds` (L68); a one-past `*q` `permission` with Flips P's clause (L78). No `inhale`
   or `assume` in any of the 34 kept `.vpr`; the lint reports only the missing MANIFEST of a non-run_tests directory.
5. **Sequencing: holds.** Refused statically (`unsequenced_modification`): `p += (p++, 1)` (and `i += (i++, 1)`),
   `*p + *p++`, `*p++ + *p++`, `p++ == p`, `two(*p++, *p)`, `*s.p++ + *s.p` (seq.c, seq3.c). Through an alias:
   `unsequenced` at run time (seq4.c L10, L20). An update beside a call that may change the cell: `unsequenced`
   (seq2.c: `*pp += setp(pp, ..)`, `x += setp(&x, ..)`, `gp += setg()`, `h.p += setp(&h.p, ..)`, and the integer
   analogues). `*q++ = *p++` over two arrays accepted.
6. **Rejections: holds.** `bool += p` (C++, rej_cpp.cpp L7); a row parameter's `m += 1` (rej_c.c L62); `void *`,
   `void **`, function-pointer and pointer-to-array declarations rejected before any update reaches the encoder
   (rej_c.c); a structure pointer whose element has an owning member, `bp++` (rej2.c L31); an enumeration operand
   `p += e` (enum_op.c L17); a pointer update in a `pure` body (`pure_function`).
7. **Loops: holds.** `q == &a[i]` verifies (l3); with no relation the read fails (loop.c l1: `null-dereference`,
   `permission`); off-by-one (l2), a wrong sum (l4), a parameter walked past its range (l6) fail. Heap loop (trap 9): h1
   verifies with no `internal` row; one step too many reported (h2 L36); a stepped heap pointer then freed reported
   (h3: `out-of-bounds`, `invalid-free`, `leak`). Walking a range parameter in a loop is a false alarm (l5; question
   237, Part D), fail closed.
8. **Flips P: holds, reproduced.** `one_past_end_clause` (lower.cpp 6895) is chosen on the VIR node (looks through
   `ReportAt` and member steps; excludes `AddrOf`, `GlobalAddr`, `ElemAddr`), used only inside `meta` message strings
   (6970, 7230, 7626, 13574), no assert changed. Re-emitted without Silicon all 166 programs round A2 kept on e2-j2
   (before Flips P): 166 of 166 `.vpr` byte-identical; 112 `.map` lines changed, all explained by the clause alone;
   1,212 `p[i]` permission rows and 770 by-name rows carry no clause (only `*ps[0]`, a dereference, matches a bracket).

## Findings

1. **Should fix: the snapshot is not green on Part B.** `run_tests.py -j 4` over the 24 `ptr_step_*` files: 79 passed,
   4 failed: `ptr_step_owning_member.c` stops in the front end (`#20 "NULL" is undefined` at L14);
   `ptr_step_owning_loop.c` gives an unexpected `null-dereference @ L21` beside its `leak`. The session worktree's
   uncommitted versions give exactly their new rows on this build (`permission @ L17`; `leak` + `null-dereference
   @ L21`), reproduced. Question 160 against invariant 1: owning_member's change (`leak @ L18` -> `permission @ L17`,
   plus `<stddef.h>`) is covered; owning_loop's added second error is an artefact of an invariant that says nothing
   about `p`, not a question-160 correction: the advisor's or the owner's; the alternative is to strengthen the test so
   it fails once. The two staging pins `reject_ptr_step_*.c` are still in the snapshot (not run).
2. **Should fix: record 0065 item 6's text.** For an owning member reached through a pointer there is no ending row:
   the value row `permission` is reported at the step. Test-mutator report 10's "leak at the closing brace" is
   superseded.
3. **Should fix: item 18's write-path list and item 6's "reported at its line" overclaim.** A store through an `int **`
   alias into an owning member (`&s.q`, `&p->q`) or an owning global (`&g`) reaches no value row at the update:
   `owner_alias_rows` (lower.cpp 4498-4517) iterates address-taken owning locals only, and the `Store`/`StoreE` paths
   (7627-7660, 13588-13620) recognise owners only by a `MemberAddr` or `GlobalAddr` address. o_alias.c x2-x4 step an
   owner and verify (correct programs: step and step back, or free then null). Every consumer of the interior value
   reports it: the hand-back (o_alias2.c x5 L26 `permission`), an `owns_block` callee (x8 L50), `free` (x9 L82
   `invalid-free`), the end of scope (x10 L96 `leak`), the global's return (o_alias.c L23), `main`'s end
   (main_alias.c L17 `leak`). The same route exists without Part B through `*pp = &(*pp)[1]` (x5b L34, x8b L68). Fix:
   add the rows for alias stores into owning leaves and globals, or list the route and its consumer rows in item 18
   with a test.
4. **Should fix: `--strict-init` lets a marked local be stepped through an alias.** `int **qq = &q; (*qq)++; init(q);`
   is accepted (s1_strict.c k); the same route existed before Part B (`*qq = &y; init(q);`, s2_strict.c d). Strict mode
   only adds rejections (record 0042 item 8), so no verification outcome changes; it contradicts question 475's
   "refused at the update". Fix: refuse taking the address of a marked local under strict mode, or list the route in
   record 0042 item 8.
5. **Should fix: missing tests (invariant 2).** (a) the strict refusals of a stepped marked global and member
   (encode.cpp 2374-2381; s2_strict.c L20/L27/L34); (b) update values through `StoreE` on a pointer cell and compound
   values on a local (ptr_step_cell.c's Pins says "StoreE" but every function is a statement; v_values.c and its twin
   are ready); (c) a twin for the walking pointer's relation (ptr_step_loop_wrong.c only gets the counter wrong: e.g.
   `CERASTES_CHECK(q == &a[n - 1])`); (d) an update beside a call that may change the cell (seq2.c); (e) the C++ lvalue
   forms, accepted and refused; (f) a C test stepping a structure pointer (sp_step.c), the structure-pointee refusal at
   an update, the enumeration-operand refusal.
6. **Note: wording.** `ps[0]--` before the start reads "forms `ps[0] - 1` beyond one past the end"; the
   `unsequenced` message beside a call says "in an order C leaves unspecified" in C++ too, where C++17 orders
   `E1 op= E2` with E2 first (also the integer forms).
7. **Note: question 343 is reached through Part B** (a stepped structure pointer returned, or passed to a callee with
   no atom: exit 3, q343.c L19, L28). Fail closed; Part X.
8. **Note: `p += e` reads the base before the operand** (lower.cpp 14146-14147); C++17 evaluates E2 first; every
   order-sensitive case probed is refused or reported.
9. **Note: two false alarms, fail closed:** loop.c l5 (question 237, Part D); t6_taken.c ok3 (an address-taken range
   parameter, stepped then read in a loop).
10. **Note: two backstops have no reachable test:** the `void *` and function-pointer branches of `pointer_pointee_ok`
    at an update (the declarations are rejected first); `ptr_step_reject_pointee.c` holds only row-pointer rows.
11. **Note:** `e2b_trap6_stepped_param_loop_one_iteration` does not discriminate under the `scan_assigned` mutation (as
    il-analyst-3 says); the other two trap-6 cases do.

## Reproduced / not
Reproduced: report 13's VIR self-test (3725 / 640, 0 problems); the 27 `e2b_*` cases through Silicon (27 of 27);
Part B's test results (finding 1); Flips P on 166 programs. Not reproduced: the 7,708-program regen/vprdiff and
rejections.py over 2,755 runs; native compiles; S51 (b) timing; the full check. Not read: the doc pages and the
session's uncommitted record amendments beyond item 6; check.cpp's Sequencer code (probed instead);
selftest_cases41.inc beyond 4 cases; the mutation runs.

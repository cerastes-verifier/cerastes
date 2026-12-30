# T-0 for Part N (M4.8 session 1; base 6a648313a2 = HEAD 1a51161637's src/; run 2026-12-30 01:21 to 01:23Z)

Where run: clang4 lane, frozen base binary built from this tree (container cerastes-m4.8, ubuntu 26.04), `cerastes verify --std=c23|c++20 --timeout=300`,
4 jobs. Programs: S/t0/*.c. Raw outputs, .vpr, maps and Silicon reruns (.sil, for the Viper line of each failed row): S/t0/out/.
Per-row listing: S/t0/rows.txt (S/lane/t0_table.py). "Method" = nearest `method` head above the failed row's Viper line; "C fn" = it with `__wf` stripped.
Every entry gave the same exit status, failed rows and methods in both modes. No timeout, no unmapped line, no memory kill. Times 4 to 26 s.

| entry | program | exit (C23 / C++20), s | printed user errors (C fn: category, line) | internal rows (method) | every internal row beside a user error in the same C fn? |
|---|---|---|---|---|---|
| E8 (body) | e8_body.c (drop frees p, contract keeps owns(*p->c)) | 3/3, 5 | **none** | none | NOT COVERED: the failure is of another kind (below) |
| E8 (call) | e8_call.c | 3/3, 5 | use: permission L6 (__wf); f: permission L9 (__wf) | none | NOT COVERED: the failure is of another kind (below) |
| E10 | e10.c (write through a reads_range element beside a second range, in a loop) | 3/3, 16 | f: permission L8 | f: invariant.not.preserved, "automatic permission invariant of this loop" (L7 in C23, L6 in C++20), f_f__0 | yes |
| E11 | e11_empty.c (body empty) | 3/3, 5 | f: permission L4 (__wf), L7 (three: aliasing, `*p`, `*q`) | f: "a pointer parameter points into its block" L7, f_f__0 | yes |
| (E11 note) | e11.c (body `(void)p; (void)q; (void)c;`) | 1/1, 7 | f: lifetime L7, permission | none | n/a: `(void)q` on the bad path hides the internal row; the variants usep, ret, other, swap (S/t0/e11v) give exit 3 as e11_empty; useq exits 1 |
| E12 | e12.c (pass-through without the `*pp == old(*pp)` tie) | 3/3, 9 | ok2: permission L13 (two: `*pp`, `**pp`) | ok2: "Silicon's own check of the postcondition of `ok2`" L10, f_ok2__1 | yes, mechanically (see notes) |
| E13 | e13a `return &(p + 3)->x;` | 3/3, 9 | f: out-of-bounds L7 | f: "the pointer a function returns is well-formed", f_f__0 | yes |
| E13 | e13b `return &p[3].x;` | 3/3, 9 | f: out-of-bounds L7 | the same, f_f__0 | yes |
| E13 | e13c `sinki(&p[n].x);` | 3/3, 9 | f: out-of-bounds L20 | f: call.precondition, "own check of the precondition of `sinki`", f_f__2 | yes |
| E13 | e13d `return &p[n].x;` | 3/3, 9 | f: out-of-bounds L16 | f: "the pointer a function returns is well-formed", f_f__1 | yes |
| E14 | e14b (g11b: contract type) | 3/3, 25 | use: lifetime L14; filler_fn (method fnptr_ext_3__wf): permission L5 | use: f_use__6 (own check of precondition of `first_fn`, L15); **fnptr_call_3**: 2 postcondition.violated + 3 assert.failed (L3, L5) | **NO**: method fnptr_call_3 (the synthetic method of a call through a function pointer) has internal rows and no user error; the user error on the contract stands in the method fnptr_ext_3__wf |
| E14 | e14c (g11c: declared-only function) | 3/3, 25 | use: lifetime L14; fill: permission L5 (__wf) | use: f_use__5 (own check of precondition of `first_fn`, L15) | yes |
| E23 | e23_formal_no_atom.c | 3/3, 4 | x4: permission L4 (__wf), postcondition L5 | x4: postcondition.violated (own check, L4), f_x4__0 | yes |
| E23 | e23_g2.c | 3/3, 5 | g2: permission L8 (__wf), postcondition L9 | g2: postcondition.violated (own check, L8), f_g2__0 | yes |
| E24 | e24_unframed_plain.c | 3/3, 5 | use: permission L5 (__wf), lifetime L9 | use: not.wellformed, "well-formedness of the contract of `use`" L5, f_use__0 | yes |

## The other kind of failure (E8)

Both E8 forms exit 3 through the **wrong-reason** path, not an internal row: `Silicon reported assert.failed at line 56 (body) / 67 (call) of the
program for the reason "insufficient.permission", not a failed assertion`. The failing row's category is `permission` (a user category: "returns without
owning `*p->c`", "calls `use`, which needs to own `*p->c`, without owning it"), which is not printed. 1709's rule reads rows of category `internal` only,
so neither form is covered, and in e8_body no user error is printed at all (the record 0058 note's "a user `permission` is right" does not happen).
No other entry has a wrong-reason, unmapped, timeout or unclean failure.

## Facts the record should not miss

1. A synthetic method (`fnptr_call_N`, and `fnptr_ext_N__wf` for a contract type's own well-formedness) is not a C function. With "nearest method head,
   `__wf` stripped", an internal row in `fnptr_call_N` can only be covered by a user error in that same synthetic method, which e14b shows does not happen.
   So e14b keeps status 3 under the rule as worded (fail closed).
2. E12: the tied twin (`*pp == cerastes_old(*pp)` in ok2's and f2's `ensures`) verifies in both modes (S/t0/e12v, lane runs/e12). The two user
   `permission` errors of the untied program are printed beside an internal postcondition row of the same function; I did not establish whether they are
   right errors or follow from the same defect. The triage (l. 224) says E12 shows no user error first; it does print two here. E12 is S19's (plan §2),
   not Part N's.
3. E14c's user errors (lifetime in `use`, permission in `fill__wf`) are real consequences of the untied contract as far as the report of M4.7 goes
   (auditor-report-2.md:27: with the tie g11e/g11f verify); I did not re-run the tied twins.
4. In E11, E12, E23, E24 and E14 some user errors stand in the `__wf` method and the internal row in the body method (or the reverse): the grouping must
   strip `__wf` (a same-Viper-method rule would miss E11's partner row).
5. Category `internal` rows can carry user-looking texts (e14b: "returns without owning `*b`, which its contract promises"); a note that prints the map's
   message as is would say that.

E9 is not Part N's (2205). Every entry except E11's `(void)q` variant still fails as the notes say.

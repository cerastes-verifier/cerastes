# edg-backend-b report 2 (M4.7 s2): the owning `static` local is refused in the encoder; the tree builds and conforms

Written about 02:13Z 22 Dec. Point 3 (the proofs) not started: it waits for the freeze.

## Outcome
- [R] A `static` local whose implicit atom brings a block, and which reaches `fnptr_ext_<k>`, is refused at its
  declaration with `cerastes-unsupported_declaration` (no rejection tag existed: today's failure is a `permission`
  verification row from `fnptr_ext_<k>__wf`). `src/backend/encode.cpp`: `add_static_local_atoms` collects,
  `refuse_owned_on_trusted_method` reports, once per local. Condition, read from the two clauses that bring a block:
  `g->owning || (struct && !owning_leaves(struct).empty())`, and only on a function with `fn_ext`.
- [R] Text: "the `static` local `p`, which owns heap memory (`owning`) and which a function reached through a function
  pointer may change: no contract can say what it owns afterwards (declare it at file scope, where a contract names it:
  M8, record 0076 item 8) is not supported by "cerastes verify" (decision 0012)"; a struct says "(an `owning` member)".
- [R] Refused only what was rejected before. Probed before and after (`edg-backend-b/own/`, c23): owning pointer, struct
  with an owning member (used or not), nested member, owning pointer to a struct, a `ref_to_uninit` owning member, a
  `static` owner behind an exported caller all failed before and are refused now; a `static` owner no escaped function
  reaches, a plain `static` pointer and a struct without owning members verified before and after; arrays of such
  structures and arrays of owning pointers are refused by older rules.
- [R] The way out works: a file-scope `owning` variable named in `keep`'s contract verifies (c23, c++20).
- [R] `format.sh --check`: 140 files conform (I ran the formatter on `encode.cpp` alone). Build: no error or warning.

## Probes for the test-mutator (`build/m4.7/s2/edg-backend-b/for-tests/`, each c23 and c++20, lines as the file stands)
| File | Expected |
|---|---|
| `own_static_pointer.c` | `unsupported_declaration` L5 |
| `own_static_member.c` | `unsupported_declaration` L6 |
| `own_static_nested_member.c` | `unsupported_declaration` L7 |
| `own_static_struct_pointer.c` | `unsupported_declaration` L6 (one report) |
| `own_static_reached.c` | `unsupported_declaration` L5 |
| `own_static_not_escaped.c`, `own_static_no_owning_member.c`, `own_file_scope.c` | verified |
| `adv_exported.c` / `adv_static.c` (report 1) | `check` L15 / verified |
il-analyst-b's self-test case `fnptr_ext_owning_static` is VIR built by hand and is not reached by this refusal.

## What Part X should know
1. [I] A declared-only function carries the same atoms (question 717), so its `__wf` would draw the same tie rows in
   units with no function pointer. This refusal keys on `fn_ext` and must not be widened as it is: a unit accepted today
   would become rejected. Part X needs either tie rows skipped for implicit atoms (il-analyst-b's option (c): an argument
   and an audit) or another way.
2. [R, grep, no run] Tests with such a local: 22 (`edg-backend-b/partx-statics.txt`). Of them, the only one that also
   declares a function without a body (vlibc's apart) is `tests/memory/negative/owning_field_cover_fresh_leak.c`
   (`get`, called by the exported `pick`; its line is `error leak @ L31`, so a change of its verdict is the owner's).
   Searched: `tests/` and `doc/modules/ROOT/examples`, block-scope `static` with `owning` or of a struct with an owning
   member, and body-less declarations in the file itself (none of the 22 includes a local header).

Also changed: `internal/encoding.md` (one paragraph in the encoder's function-pointer subsection).
Not run: lint, self-test, full suite, regeneration, `rejections.py`, box.

# Questions settled with the advisor in session 1 (for handoff §8; numbered from 468)

- **468 (Part A, S51 (b))** Fail closed: until the C++ conditional value is built, C++'s `null + 0` is reported
  (`null-dereference`), a false alarm in C++. S51 (b) verified the conditional value, but its cost was measured
  under a box load of 5 to 67 from another tenant (medians 0.94 to 1.07 of C's, spread ±25%), which does not
  decide the 10% line. **Taken:** the lowering builds the non-null form first in both modes; the conditional form
  for C++ is a sub-step of its own, built only if a re-timing inside the window on interleaved C and C++ pairs
  shows no more than 10%. *Alternative:* build the conditional form now and switch if the re-timing fails.
- **469 (Part A, Flips P)** No soundness content (a message in position maps). The `*p` row's new clause ("…, or
  `p` may be one past the end of its object") goes on the `permission` rows of a place reached by dereferencing a
  pointer value with no bound row before it (`*p`, `p->m`, the last step of `p->q->m`, an unnamed object), at
  `deref`, `store`, `cell_write` and the leaf-store loop: inside A5's named functions, so inside the pre-approved
  flip. Not on `p[i]` (its `out-of-bounds` row comes first) nor on places by name. Keyed on the VIR node, not the
  message text; the clause names the dereferenced pointer as the row spells it ("the pointer" when unnamed).
  Counts over the baseline's maps: about 1,900 programs. *Alternative:* plain `*p` only (about 1,145 programs).
- **470 (Part A, the compiler cells)** Fail closed (each a rejection of a correct-but-warned program, as the
  owner's strict-reading rule has it). Rejected: `p + i`/`a + i` in a truth test or a null comparison, as `&p[i]`
  is (`array_address_null_test`; GCC `-Waddress` at `-Wall`); `return a + 1;` (`return_local_address`, both modes;
  clang in both, GCC in C); `p + 1 == p + 1` and `p < p` (`self_comparison`; after edg-backend lists every caller of
  `same_pure_expr`); `*p++ = *p`, `p = p++`, `*q++ + *q` (`unsequenced_modification`, both modes; GCC
  `-Wsequence-point` at `-Wall`); an ordering against a null constant, by the encoder in both modes (cerastes'
  front end accepts it in C++ too, P86 (e)). Accepted (no compiler warns): `i + p` with `char`/`bool`, `p - p`,
  `(a + 1) + 1`, `&a[1] + 1`, `(p + i)->x`, `p ± u`. *Alternative:* follow clang only.
- **471 (Step 0, staging pins)** Fail closed. `owns_block` of an element's value (`owns_block(a[1])`,
  `owns_block(a[1].q)`) is record 0065 item 1's M4.8 row; `owns_block` of the address of a local object (a local
  array's decay, `&s.q`) is never the start of an allocation and is rejected with no session (record item 18).
- **472 (Part B)** Fail closed: C++'s `bool += p` (P86 (a) R-a2) is rejected by the target's type
  (`unsupported_expression`, M8).
- **473 (Part A)** Fail closed either way: `m + i` of a row parameter is `&m[i]` (P86 (d), the expected branch), so
  the record's conditional M8 row for row pointers is lifted. *Alternative:* keep it rejected (the plan's cut 4).
- **(Part A, soundness, no choice)** Arithmetic and ordering on `void *` and on function pointers reach the encoder
  in C (P86 (a) R-a1: warning #1143-D only); every new case tests the pointee and rejects them, with a check.cpp
  backstop and must-reject pins; audit round A reads it first.
- **474 (Part A, folded forms and row pointers)** Fail closed either way. The gate opens in code and in an address
  constant the front end folds (`const_depth <= addr_const`): `ga + 2` and `&g + 1` are read as `&ga[2]` and
  `&g[1]` (consistency with `&ga[2]`, which is accepted in code today; the reason first given, that Flips A's C++
  `&g + 1 == &h` needs it, was wrong: C++ folds that whole comparison to an integer constant, question 478); a folded
  integer constant over addresses (`&ga[1] < &ga[2]`, `&gs.x < &gs.y`, `&ga[3] - ga`) keeps today's rejection (M8). Of a row
  parameter only `m + i` is built; `m - i`, a difference and an ordering of two row pointers are rejected by the
  encoder at their C line (M8). *Alternative:* keep every folded form rejected (`const_depth == 0`), which would
  have contradicted Flips A.
- **475 (Part B)** Fail closed: a stepped `ref_to_uninit` local, global or member under `--strict-init` is
  `uninit_ref_initialized` at the update (its assignment rule admits no step). *Alternative:* report it only when
  passed on, as for a parameter.
- **476 (Part A, wording and backstops)** No soundness content: "subtracts from `p`, which may be null"; a null
  constant operand of an ordering or a difference refused by `check.cpp` too; a `PtrDiff` result a signed
  non-enumeration integer; an annotation's refusal names record item 7 (Part C).
- **477 (Part A, the end-to-end probe)** Fail closed, each: `*(m ± i)` of a row stays rejected as `*m` is (record 0064
  item 13); C's folded `&a[3] - &a[1]` over a local array keeps today's rejection (C++ does not fold it); C++'s `&*(p +
  i)` stays rejected (as `&*p` is in C++, to be measured); for two pointers into different objects the `overflow` row
  fails beside `pointer-comparison` and the tests expect both; `void *` and function-pointer arithmetic is reachable
  only through casts. *Alternative:* build C++'s `&*e`.
- **478 (Part A, folded comparisons)** Fail closed: C++ folds `&g + 1 == &h` to an integer constant, so it keeps
  today's rejection (no rule opens `padd` inside a folded integer constant: it would reach `case` labels and array
  bounds, where the record has no rule); the plan's Flips A row for `global_address_arith_cpp.cpp` does not happen.
  The widening of 474 is narrowed to `p + i` and `p - i`: a difference and an ordering stay closed inside any folded
  constant. *Alternative:* option B, `padd` and a scalar global's `&g` opened inside a folded integer constant in a
  function body.
- **479 (Part A, row pointers; reverses 473)** Fail closed: all pointer arithmetic on a row pointer (`m + i` too) is
  rejected at its C line (M8). A frozen measurement found that no position takes `&m[1]` as a value today (a call
  argument, an initializer and a comparison are each `unsupported_type`), so `m + i` would have no consumer and no
  positive test (invariant 2). *Alternative:* keep `m + i` accepted with no position that uses it.
- **480 (Part A, audit round A)** Fail closed, each. (1) A structure copy from a pointer formed by arithmetic whose
  structure has an array member is rejected at its C line (M8): its Viper is correct but the lint refuses it, and an
  accepted shape no test may hold cannot meet invariant 2. *Alternative:* a lint rule admitting a minus offset and a
  nested `loc` base in the slot-root reader (beside the amount and kept-flag rows: the owner's). (2) EDG's
  discretionary warning #170-D (`pointer_outside_base_object`) is allowed in a verified or failing test's rows, by a
  sentence in record 0065. (3) Audit finding 1 (a call's message spells `*p + 2`) is fixed for the new forms only, so
  no existing map changes. (4) Audit finding 3 (`return &(p + 3)->x;` and the older `return &p[3].x;` reach an
  `internal` row after the right user error: exit 3) is not taken: it predates Part A and fails closed; listed for
  M4.8.
- **481 (Part A, S51 (b))** Fail closed: the re-timing in the window (medians of C++ against C: 1.127, 1.076, 0.977,
  at a box load of 24 to 45 from another tenant) puts one program over the 10% line on a measurement that is not
  clean, so the non-null form stays in both modes and C++'s `null + 0` and `null - null` are reported, a listed limit
  (M8; the owner's 458); whoever lifts it re-times on a quiet box. *Alternative:* re-time again before deciding.
- **482 (Part B, audit round B finding 4)** Fail closed (strict mode only adds rejections): a marked local stepped
  through an alias under `--strict-init` is not refused (nor was `*qq = &y;` before); listed in record 0042 item 8,
  with refusing `&q` of a marked local under strict mode as M4.8's; question 475's "refused at the update" narrowed
  to a step by name. *Alternative:* refuse `&q` of a marked local under `--strict-init` now.
- **483 (Part B, audit round B finding 3)** Fail closed in straight-line code (every consumer reports the interior
  value), open in loops until probed: a store through an `int **` alias into an owning member or global (the step and
  the older `*pp = &(*pp)[1]`) reaches no value row at the update. Record 0065 item 18 says so and carries it to
  Part H1 as a trap; a loop probe decides before Part B's commit (a missed leak, if one verifies, goes to the owner).
  *Alternative:* add value rows for alias stores into owning leaves and globals (changes existing Viper: the owner's).
- **(Part A/B, test mechanics)** `ptr_step_owning_loop.c` and `ptr_arith_add_null.c` are rewritten to fail once
  (`live(p)` or an invariant that says `p != NULL`), not given a second row (the advisor).
- **483, corrected by 485 (Part B, round B finding 3 and short read B2)** No missed leak (fail closed): the loop probe
  found every interior value in an owner reported where its block would leave. The reason is not "every owner update
  passes a value row" (false: an alias store reaches none) but that each offset-less loop exemption term only carries a
  token its invariant holds, and every exit row carries `offset_of == 0` (record 0065 item 18, record 0059 item 10
  amended). Stale held ghosts add false alarms only. Pins: the cm3 and mn_null pairs (and cg3, md if under 120 s), the
  o_alias pins. A trap for Part H1. *Alternative:* value rows at alias stores into owning leaves and globals (changes
  existing Viper: the owner's).
- **484 (Part A, short read B2 finding 2)** Fail closed (each verifies correctly): the copy guard covers place steps,
  not value roots; a copy through a comma (C23) and through a pointer local is lint-refused (S9, with 442; no test may
  hold it); a copy through `?:` lints clean only because the copy's base is opaque to the lint (an S9 admission;
  pinned). *Alternative:* reject a `?:` or comma root in the guard (a src change before Commit 4).
- **486 (Part B, short read B2 finding 3)** No soundness content: six committed self-test cases' expected message
  text gains "before the start or" with the wording fix; category, line and count unchanged (checked by the inverse
  rewrite): a re-point by name, listed in status.

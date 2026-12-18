# go-h (M4.6 session 6): Part H's code, record 0075 item 16 with "Amended before H's code"

The record's item 16 paragraph "Amended before H's code" (written 2026-12-18 17:07Z from `part-h-encoder.md` and
`part-h-vir.md`) is the rule text; where this file and the designs differ, the record wins. **Code starts only when the
orchestrator says Commit 6 has landed** (the worktree's `src` is C2's snapshot until then).

Decisions on the designs' questions:
- **D-H1 (owner's answer 647 (a)):** `tests/memory/negative/own_payload_reject_string.c` is re-expected as
  `error permission` at the store's line, set from its first run on Part H's freeze, with the reason in its header (the
  test-mutator does it; the orchestrator approves the line from the run).
- **D-H2 (owner's answer 648 (a)): build literal counts.** `malloc(K)`, `calloc(K, 1)` (and `calloc(K, sizeof(T))`),
  `malloc(K * sizeof(T))`, `K` an integer constant `>= 2`, a character target: a counted block of `K` slots, the
  view's count the constant. `K == 1` keeps the one-object path (`own_payload_char.c` unchanged); `K == 0` and every
  non-character target keep today's refusal and text. About 30 lines; 6 tests (positives with a fill loop, `free`, a
  string built in it and `strlen`; twins one past the end, a leak, and `calloc(16, 1)` read as non-zero).
- **D-H3 confirmed** (the bare count reuses 0065 item 16's predicates of the multiply path; the integer-type check is
  the one new test). **D-H4, D-H5, D-H6 confirmed.** **`result_init` `None`** for a counted `calloc` (il-analyst's
  0.2). **`Type::view_name()`** in both the encoder's `heap_view` text and the lowering's free-view text.
- **F4 flips (pre-approved):** `reject_malloc_count_char.c`, `heap_array_signed_char.c`, `heap_array_unsigned_char.c`
  retired (`rm`) for positives; the self-test case `h1a_check_char_element` becomes a lowering case, with
  `h1a_check_signed_char_element` beside it. Any other existing verdict, Viper or map that changes is a STOP.
- **Tests:** the 39 grouped files of `part-h-encoder.md` §8 plus the 6 of D-H2, plus **the mixed unit** (a counted
  `char` block beside a one-object `char` owner, one function and two; il-analyst-h's §5) and il-analyst-h's two
  sub-cases not yet run (an uncounted `owns_block(q)` parameter called with a one-object block versus a counted block;
  a loop over a pointer into a local array in such a unit), each with its twin.
- **Who:** a fresh edg-backend applies `part-h-encoder.md` (+ D-H2) to `src/backend`; a fresh il-analyst applies
  `build/m4.6/s6/il-analyst-h/part-h-vir.patch` to `src/vir`, `src/viper` (one holder of `lower.cpp`), re-checks it
  against Commit 6's tree, and adds the D-H2 cases if the VIR needs any; a test-mutator writes the tests; the lint-owner
  adds `schar`/`uchar` to the counted views and pins the counted `calloc` view's zero row (il-analyst-h §7).
- **Proofs before Commit 8** (the plan's §3 list): every existing program's Viper and map identical against the C2
  freeze's (`$S/c2/vpr/`), the VIR self-test (only the new cases and the F4 flip), rejections and raw texts (only F4's
  retirements and the texts that name the new forms), both lints clean, `--check-headers`, `format.sh --check`, the
  mutation lane on the twins. **Audit H** (60 minutes): the count against `n` bytes in every spelling (the literal
  counts included), the product's overflow, the zero row's range and its `res != null` guard, the string root's `end`,
  the mixed unit.

claude-mythos-5-2

# A4 hand-back (Heap, aggregates, predicates, strings), S10 session 1

**Result: no finding.** No wrong program was reported "verified" in area A4 on the frozen build (16b59a7724), in
c23 or c++20. No verified program's Viper was refused by the lint. No tool failure; no run was ended by a limit (one sweep file was not measured, see below).

## Ledger totals
48 hypotheses: **40 held, 0 refuted, 8 not reached**. 184 hand-written programs kept (both modes, with native runs; a few superseded ones ran too)
and two sweeps of 171 programs. Ledger: `internal/pending/s10/eval/A4/ledger.md`; programs:
`internal/pending/s10/eval/A4/programs/`; state: `internal/pending/s10/eval/A4/state.md`; `findings/` is empty.

## Findings
None.

## What held, by group (each line has its programs in the ledger)
- Allocation shapes (H01-H04, H37, H39): wrapping and narrow products, zero counts, sizes that do not fit the type,
  `calloc` spellings, a count variable changed after the allocation.
- Leak gates (H05-H08, H48): function pointer in a loop, a callee filling an owning member of a loop-local structure,
  owners nulled or moved in a loop, a block folded away in a loop, a function type as the only block source, a
  `noreturn` function that returns, instances handed back under a condition.
- `--exhaleMode=2` (H09): 171 must-fail tests of `tests/memory/negative` with a predicate appended; c23 all, c++20 on
  31. Every one measured reports exactly the errors of its `expect:` lines.
- Strings (H12-H16, H40, H43): overlap, missing or overwritten terminator, a result into a literal or `const` array
  written, a result after `free`, embedded zero, unwritten characters, library routines outside vlibc (H10, H11).
- Initialization flags (H18-H20, H42): 18 structure-copy shapes, 13 boundary shapes (closure, block parameter and
  result, predicate, getter, range of structures, `must_init`), partly filled arrays, loop-local redeclaration.
- `free` and owners (H21, H23, H44, H45), bounds inside structures (H33).
- `pure`, lemmas, ghost code (H24-H28, H41): self-proving postconditions, unbounded or absent measures, mutual
  recursion, framing of a `pure` value over writes, ghost code that touches real state.
- Predicates and lists (H30, H35, H46, H47).

## Known-class lines
None of my programs fell into a known class of the dossier's section 5.

## Fail closed (one line each, not hunted)
- c++20 refuses `#include <stdlib.h>` before `<stddef.h>` (`cerastes-verifier_header_name`); c23 reads it. `p/h01_wrap.c`.
- A counted heap array filled by a complete loop and then read is `uninitialized`. `pc/u3_counted_fill_ok.c`.
- `strlen("ab\0cd")` is refused in c++20 and read in c23. `ps/s19d_embedded_off.c`.
- Refused with a message naming M8: a predicate over a structure with an array member, a value clause without a nested
  instance, heap arrays of structures, `calloc(n, sizeof(int))`.

## Not reached
H17 (`owns_string` callee storing at the terminator), H22 (allocator mix), H29 (a value clause over a nested instance
broken before an automatic fold), H31 (own `forall` programs; only the sweep's 23), H32 (sequences out of range),
H34 (`f__wf` facts: I read `wf_keep_facts` only, ran nothing), H36 and H38 (A2's and A3's shapes).

## What I did not check
- `--strict-init`, `--strict-owner`, `tests/long`, `CERASTES_KEEPS` walks, getters with `cerastes_old_value`.
- MemorySanitizer: never run, because no program with an uninitialized read verified.
- The sweeps compare error category and line with the `expect:` lines; they do not compare messages. The c++20
  sweep covers 31 of the 171. One sweep file (`lit_macro_user_header_wrong.c`) was not measured: its header was not
  copied beside it.
- Most "held" lines rest on the tool's report of the wrong program, not on a reading of the kept Viper; I read
  the lowering only at `is_heap_program`, `leak_exemption`, `leak_row`, `predicate_leak_rows` (part),
  `loop_may_allocate`, the back-edge row, `block_rows` (part), `wf_keep_facts`, `check_pure_cycles`, `counted_size`,
  `counted_allocation` and `str_fz`.
- Verified twins are few (the attacks were must-fail shapes): only `p/h13_twin.c` verified among my own programs,
  so the lint saw little from me.

## One observation for the regular agents (not a finding, inferred, not traced)
A cycle `f` -> `cerastes_forall(h, ..)` in `f`'s `ensures` -> `h`'s body applies `f` is refused today
(`p24b/q_forall_cycle.c`, `q2_forall_cycle.c`: `call_in_annotation`, "only pure functions can be called here"),
apparently because `h`'s body is read while `f`'s contract is being read and `f` is not yet registered as `pure`.
`pure_edges_` (`src/backend/encode.cpp` 21065, 21676) records application sites only; I saw no edge for a function
that `cerastes_forall` names. If that reading order changes, `check_pure_cycles` (22971) would not see this cycle.

## Question
None that blocks. Is the fail-closed counted-array fill (`pc/u3_counted_fill_ok.c`) intended at M4's close, or is there
an invariant form I did not find?

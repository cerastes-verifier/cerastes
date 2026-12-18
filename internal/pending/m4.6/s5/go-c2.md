# go-c2 (orchestrator, 2026-12-18): Part C2 (`const` arrays, record 0075 item 11) as built, settling the two designs

Read record 0075 item 11's paragraph **"Amended before C2's code"** (a) to (g) (`internal/decisions/0075-chars-and-strings.md`): it
wins over both designs. The designs: `build/m4.6/s5/part-c2-encoder.md` (edg-backend-c2d) and `build/m4.6/s5/part-c2-vir.md`
(il-analyst-c2d); C1's settlement `build/m4.6/s5/go-c1.md` and its fix round `go-c1b.md`.

**Edits under `src/` wait for the line `SRC OPEN` at the end of this file** (written when C1's fixed freeze `frozen/c1b` exists and is
snapshotted; until then C1's fix round edits `encode.cpp`, `pp_scan.cpp`, `lower.cpp`, `check.cpp`, `selftest_cases68.inc`). Read,
probe on `frozen/c1` (or `frozen/c1b` when it exists), plan the code meanwhile.

## Settled
- **Where the designs differ, `part-c2-vir.md` wins:** no `__wf` group (the contract read's framing disjunct and the pre/post tie,
  section 0 item 1 and section 2.8; encoder N5 dropped); the mapped failing row of section 2.10 for a callee that holds K and receives a
  pointer rooted at K (M8); a pointer local tied to K accepted (item 6 (iv)); the store message N8 not needed (K3 refuses first);
  `check_program`'s K1 to K13; the self-test cases in a new `src/viper/selftest_cases69.inc` (the orchestrator keeps its `git add -N`).
- **The encoder (`part-c2-encoder.md`)**: one `const_array_gate` at the three sites (local, global, `static` local), every other caller
  of `array_vtype` keeping an S15 text of its own (a `const` row parameter: "S15, ruling 352"); `Global::read_only` set once, with
  `make_unknown`, `add_static_local_atoms`, `address_target` and `spec_scan_expr` as its section 3 says; the cells from `Global::elems`
  only; **rule E** (a folded `K[c]` is the initializer's cell, no read, no holder; a pointer form under a fold refused); the site table
  of section 5.1 against the VIR's K2; decay through `StrRoot::Array`.
- **Decisions (defaults taken; each fail closed):** `bool` and enumeration elements refused (S15, a pin); C++ `constexpr` arrays
  accepted (probe them end to end first: if any `constexpr` form does not go through the gate and rule E as a `const` one does, refuse
  it, M8, and say); a `const` array as `memcpy`'s source not built; no size limit; `main`'s loops carry every read-only group.
- **Pins (F3's `const` half):** `tests/memory/negative/array_reject_const_array.c` retired (its rule is built); the `const` line L11 of
  `global_array_reject_qualifiers.c` lifted (L12, L13 keep tag and line: the test-mutator splits the file: a pre-approved Flip only for
  that row); text-only changes allowed in `array_rows_reject_const.c`, `array_literal_reject_const.c`, `struct_array_reject_members.c`
  L26, `static_local_const.c`, and the three gates' texts (no "M4.6" left for a form C2 does not build). Any other existing pin's tag,
  line or text changing is a STOP.

## Order
(1) il-analyst-c4 (`src/vir`, `src/viper`): `Global::read_only` and the holders' generalization first (message the orchestrator when the
encoder can compile against them), then K1 to K13, the lowering (section 3), the self-test cases. (2) edg-backend-c4 (`src/backend`): the
gate, the flag, rule E, the sites, the refusals, `internal/encoding.md`; probes through the hook. (3) The lint-owner: RO1 to RO7
(`part-c2-vir.md` section 4). (4) One joined build, frozen as `build/m4.6/s5/frozen/c2/` by the edg-backend; the proofs of go-c1b.md's
list against `frozen/c1b`'s regeneration (only the new C2 tests and the F3 pins differ). (5) The test-mutator's C2 tests
(`tests/memory/const_array_*.c`, S61 (b)'s four `s61_b_table*` fixtures) on the freeze. (6) Audit C2 on the snapshot.

## Source open (00:51Z)
C1's fixed freeze exists (`build/m4.6/s5/frozen/c1b/`, src tree `7a85579d`, snapshot `refs/tmp/m4.6-s5-c1b`). C1's re-read may bring a
small fix in C1's code: it goes through the orchestrator. The regeneration to compare C2 against is edg-backend-c3's proof regeneration of
frozen/c1b (its report names the directory). Builds through `flock`, as always; build/cerastes may be rebuilt now (C1's test runs use
their own worktree `build/m4.6/s5/run-c1b`).

SRC OPEN

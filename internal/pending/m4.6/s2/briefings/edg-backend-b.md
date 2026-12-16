# edg-backend (a fresh instance), M4.6 session 2: Part B's header, readers and call shapes (record 0075 items 3, 4, 6)

Read first: `build/m4.6/s2/briefings/common.md` (rules for every agent) and `part-b-common.md` (Part B's scope, the
interface files, the order, your share: **1 verifier run**); **record 0075** items 3 to 7 closely and "Not built";
record 0060 items 3 and 6 (a range's count; the share lent at a call), record 0065 item 13 (a pointer local's place:
the root of item 6 (iv)), record 0041 item 12 only for the call-edge style; how `cerastes_old` is read by shape in
`include/cerastes.h` and `src/backend` (the model for the new atoms and the term in both spellings). Your Part A
predecessor's reports `build/m4.6/s2/edg-backend-report-2.md` and `-3.md` show the state of `encode.cpp`. **Your
files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`, and `src/backend/diagnostics.def` (the tag `string`
is declared there, as `char_subscripts` is). Role name `edg-backend-b`: reports
`build/m4.6/s2/edg-backend-b-report-<k>.md`, state `build/m4.6/s2/edg-backend-b-state.md`.

## 1. First: `build/m4.6/s2/part-b-encoder.md` (before code; hand back when it is written)

- The spellings: `cerastes_string(s)`, `cerastes_owns_string(s)`, `cerastes_strlen(s)` in C, `cerastes::string(s)`,
  `cerastes::owns_string(s)`, `cerastes::strlen(s)` in C++ (check the C++ names against `include/cerastes.h`'s
  existing ones and say if any collides), each read by shape as `cerastes_old` is, natively compiled to nothing.
- The readers: where each atom may stand (item 3: a `requires` over a pointer parameter to a character type the
  function never assigns; in the `ensures` only to give the same parameter's atom back; one atom per parameter and no
  other atom on it; the owned atom not on a pointer to `const`) and where the term may stand (item 4's list, and its
  count forms), each refusal with its tag (`string`, new, with its `src/backend/diagnostics.def` line and a rejected test),
  line and text, homes per `part-b-common.md`.
- Item 6: how each argument shape is identified in the IL after peeling array-to-pointer and qualification
  conversions (case (ii) `p`, `p + i`, `&p[i]`; case (iii) a named array variable and a range parameter, with an
  offset; case (iv) the root of a pointer local through 0065 item 13's place or a never-assigned initializer), what
  the encoder hands the VIR for each (per the il-analyst's `part-b-vir.md`: read it when it appears, and say what you
  need that it lacks), and every refused shape with its text and home (Parts C and H by name; M8).
- The order of evaluation at a call: the argument's value and the ghost come from the same state (Audit B attacks an
  alias written between the argument's evaluation and the call): say how the encoder guarantees it.

## 2. Then (after the orchestrator's message that Commit 1 is cut): build it

The header, the readers, the refusals, the call shapes, `internal/encoding.md`'s paragraph. Positive identification
throughout. Build with the il-analyst's VIR when both are in (the orchestrator says when); probe through the
regeneration hook first (no Silicon), then Silicon within your share. Report as `edg-backend-b-report-2.md`
(outcome first). The proofs of the part (regeneration and `vprdiff.py` against `build/m4.6/s2/base/vpr`,
`rejections.py --base`, `rejtexts.py`, the VIR self-test, `format.sh --check`) are yours when the orchestrator
freezes the build, as in Part A (`edg-backend-report-3.md` is the model).

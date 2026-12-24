# edg-backend-b report 1, M4.7 session 6: Part S, the encoder's half (2026-12-24 01:15Z)

**Outcome: Step 3 is in the tree and built; Part S's snapshot can be cut. No Part A edit is in the tree yet.**

Files of mine changed [R: `git diff`]:
- `src/backend/encode.cpp`, `refuse_handed_out_static` only (comment and message).
- `internal/encoding.md`, the one bullet "Handed-out `static` locals on a method without a body": rule (C) rewritten for item 19, question 821 named as open.

The message [R]:
- the local could come back as its own type (`vir::static_output_type_differs` false): byte for byte as before (`... that may be the local or a part of it, ... M8, record 0076 item 8`);
- otherwise: ``... and the `ensures` of `get` gives `owns` of type `B`: what it hands back may be the local's address, taken through a `void *` as a pointer to another type, which no condition of this version says (declare it at file scope, where a contract names it: M8, record 0076 item 19)``.

Checks:
- `flock .../build.lock cmake --build build/cmake -j 14`: built (with the il-analyst's `src/vir` changes of that moment). `scripts/format.sh --check`: 156 files conform.
- The test-mutator's 32 Part S drafts and `q738_this.c`, `q738_other.c`, run with `memrun`, two at a time (`edg-backend/sS/{p,out}`): every `expect:` line matches by category and line (24 refused at the predicted lines; `fnptr_cell_static_other_type.c` L21 and L39; the positives verify; the 4 wrong-value twins report `check` at L27, L27, L31, L31) [R]. `q738_this.c` (verified before) is now refused. `q738_other.c` is the other file (a `void *`): refused, `unsupported_type`. The message of these runs differed from the final one in the words after the type only.
- My Table S0 probes on the new build (`edg-backend/sS/s0.summary`): the changes against before are results/members/loads of another type and `live`, now refused [R]. One more: `r12b` (`struct H { B *p owning; } *get()` with `owns(*r)`) was `leak`, is refused under item 19 (an `owns(*r)` of another type). Partnered-atom probes still give `permission` errors with `internal check` lines beside them (exit 3), as report 1 noted (pre-existing, fail closed). `owns_block` and `owning` results: unchanged.
- **Not run:** the rejection differential and regeneration over `tests/` for Part S (il-analyst's per his briefing), `run_tests.py`, lint, `check.sh`.

Next (Part A, Step 4): design in `edg-backend-b-state.md`. Waiting for your word that the snapshot is cut before I edit `encode.cpp` again.

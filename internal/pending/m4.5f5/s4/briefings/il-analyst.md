# il-analyst, M4.5f5 session 4 (Part D)

Read `build/m4.5f5/s4/briefings/common.md` first. You own `src/vir` and `src/viper` (the one holder of
`lower.cpp`) and the VIR self-test cases. Your share of the 12 verifier runs: 3. Reports to
`build/m4.5f5/s4/il-analyst-report-<k>.md`; state file `build/m4.5f5/s4/il-analyst-state.md`.

**Do not edit `src/` until the orchestrator says "EDIT"** (the baseline is being built from HEAD first); draft under
`build/m4.5f5/s4/il-analyst-drafts/` meanwhile. Do not build: edg-backend makes the one build that carries your
change and its own, and runs the proofs. Three small items, all from session 3's re-read of Part P
(`internal/pending/m4.5f5/s3/audits/auditor-report-9.md`, notes 4 to 6):

1. **`check.cpp`'s payload backstop** (`src/vir/check.cpp` ~1354-1364) is negative in form: it refuses a payload
   structure member that is an array or a structure held by value, and admits every other kind. Make it positive: a
   member of a payload structure is admitted when it is an integer (enumerations as VIR has them: check), `bool` or a
   pointer (`is_int() || is_bool() || is_ptr()`, or what `vir.h` names), else refused with a text that names the
   member and M8 (keep today's two texts for an array and a by-value structure, so the rejection corpus does not
   change). In your report, show that the old and the new rule agree on every kind of `vir::Type` (list the kinds from
   `src/vir/vir.h`), and for a kind where they differ, why no program reaches this backstop with it (the reader refuses
   it first: name the site). A change in any self-test verdict or rejection is a STOP.
2. **`src/viper/selftest_cases60.inc:466`** says "M4.8 backstop" where the code's refusal is M8: correct the comment.
3. **The loop entry and back-edge payload texts are pinned by tag and line only** (re-read P note 6; only the call's
   texts are pinned as text, `selftest_cases60.inc:373-374`, `k.require_map`). Add a self-test case (or extend the
   loop case that already exists for a payload) that pins, with `require_map`, the text of the payload's rows at a
   loop's entry and at its back edge (the whole allocation the payload points to: read the exact texts from today's
   lowering, e.g. the map of `tests/memory/negative/own_payload_loop_entry_record_freed.c` and
   `own_payload_back_edge_record_freed.c` in `build/m4.5f5/s4/base/` once it exists). It is a new case: the self-test
   count grows by the cases you add, and no existing case changes.

Report the diff (as a patch file under `build/m4.5f5/s4/`), the case names you added, and say "READY" when the three
are applied in `src/` (after "EDIT"). Then stay available: the soundness-auditor's Audit D may ask for a fix.

# il-analyst, briefing 1: Part S in VIR, then Part T's check (role name `il-analyst`)

Read `$S/briefings/common.md` first; then the plan's §1 (Flips of S and T), §2 items 19 and 21, §3 "Part S" and "Part T"; the record ("Amended by sessions 6 to 8" of record 0076); record 0076 items 1, 5, 7, 8, 10.

**Your files:** `src/vir/`, `src/viper/` (the self-test cases). You are the one holder of `lower.cpp`. The edg-backend holds `src/backend/`; the test-mutator `tests/`.
**Share:** two verifier runs at a time, through `memrun`.

**Step 1, Part S (first, about 30 minutes).** Item 19: `static_unclear_output` (`src/vir/vir.cpp`) loses the filter that passes over an output whose type no sub-object of the local has. An output is accepted only if it is *listed exactly*; every other one refuses the local. `same_for_output` (and `has_sub_object`, `has_inexact_twin`) then serve the "listed" test and the choice of the message: give the encoder what it needs to choose (today it calls `static_unclear_output` and gets the atom; e.g. a second helper `static_output_type_differs(const Expr&, const Global&)`): agree the name with the edg-backend by a line in `$S/interface-notes.md`. Rewrite the comments that state the old border. `check.cpp`'s recomputation goes through the same helper; its message follows.
- An atom with no pointee type (`k.atom->a == nullptr` and so on) is skipped today by `continue`: under the new rule nothing that is an output may be skipped silently. Say which atoms reach that line and make it fail closed if any can.
- The edg-backend's Table S0 (`$S/edg-backend-report-1.md`, when it is there) lists every kind of output site; a kind that `output_sites` lacks is a stop.
- *Proof of your half:* the self-test's Viper unchanged but for cases that hold such a pair (list them: a case is an expectation too, so report before you change one); the 24 files of the plan's Flips S are the only tests whose outcome changes (the rejection differential is mine, or yours if you have the time: `$S/frozen/base` is the base).

**Step 2, Part T.** `check.cpp`'s refusal "signature mentions a pointer to a function" admits a parameter `K2 **` or `K2 *const *` of a function type exactly as item 21 says (a function pointer as a parameter or a result itself stays refused); the walks of item 8 in VIR (`grants` and the marked edges, `fnptr_ext`'s atoms) through the table; one or two self-test cases (accepted; refused: a `K2 *` parameter).
The encoder's half (`fn_routine_signature`) is the edg-backend's.

Reports `$S/il-analyst-report-<k>.md`; hand back after Step 1 (the snapshot of Part S is cut then).

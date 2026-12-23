# il-analyst-d (M4.7 session 2, Part X second round): the VIR's half

Read first: `$S/briefings/common.md`, `$S/briefings/part-x2.md` (the rule), record 0076 item 8, `$S/advisor-report-4.md`,
`$S/il-analyst-c-state.md` and `-report-1.md`, `$S/interface-notes.md`. Role `il-analyst-d`: report
`$S/il-analyst-d-report-<k>.md`, state `$S/il-analyst-d-state.md`, scratch `$S/il-analyst-d/`. Your files: `src/vir/*`,
`src/viper/*`; the one holder of `lower.cpp`. **Machine share: 1 verifier run.**
1. **First (30 minutes, edg-backend-c waits):** in `vir.h`/`vir.cpp` the helper(s): "can `s`'s implicit atom cover this output
   atom of `f`" (what `cov_of`, `lower.cpp` about 12536-12620, decides structurally: every kind and root; `cov_of` calls it, no
   second copy), `static_handed_out(program, s)` over it, and the allow-list (C) (`static_output_unclear(f, s)` or the like),
   beside `static_brings_block` and `static_can_hide_block`. Say their names and meaning in `$S/interface-notes.md`.
2. `cov_of`: the restriction for a method without a body. The dispatcher unchanged.
3. `check.cpp` recomputes "handed out" and refuses (A), (B), (C) behind the encoder.
4. The message of the call row of `init_state(&st)` (`lower.cpp` about 18811, "passes `st` to `init_state` twice"): when one of the
   two is the implicit atom of a `static` local, name the local, say that the function may call back into this file, which
   may change it, and the way out (declare it at file scope). Category and position stay.
5. If small (say so if not, and leave it): the facts of a covered output stand under `!cov` only for a leaf cover of ONE local
   (`lower.cpp` about 13264-13270); with two covering locals Silicon cannot frame them and the run ends in exit 3 (`$S/audit-x/
   p/f01_…`, `f02_…`; f01 is older than this row: an existing program's Viper must not change: check with a grep over
   `$S/base/vpr` which existing files have two covering locals; if any, leave it).
6. Self-test cases: handed out by `owns`, `reads`, a formal; not handed out; each refusal; (C)'s branches.
Proofs as il-analyst-c's. Report 1.

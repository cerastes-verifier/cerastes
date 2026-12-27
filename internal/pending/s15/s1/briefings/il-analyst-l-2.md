# il-analyst-L, briefing 2: the freeze in the lowering (role name `il-analyst-l-b`; you replace il-analyst-l, who made table T-P)

Read `$S/briefings/common.md`; record 0078 (`$W/internal/decisions/0078-const-objects.md`) items 1, 2 and 13 as filed; `$S/table-t-p.md` whole (your predecessor's: every row to change with its line, the paths to the exits), `$S/il-analyst-l-report-1.md`; `$S/interface-notes.md` (il-analyst-V: the fields, what `frozen_rules` promises you, the set you keep); `$S/briefings/il-analyst-l-1.md`, "Your files", S14's functions, Steps 2 and 3 (they are yours now); `$W/internal/pending/s15/planning/spikes/out/cl_frozen.vpr` against `cl.vpr`.
**Your files:** `src/vir/lower.cpp`, `src/viper/selftest_cases105.inc` (new; `git add -N`), its line in `src/viper/selftest.cpp`'s include list. **Share:** 2 verifier runs here.

**The code** (Steps 2 and 3 of briefing 1), with what T-P settled:
1. `freeze` at the very end of `stmt()` when `s.freezes != nullptr`, and right after a parameter's copy-in; the set of frozen locals whose freeze has been lowered: taken at the jump, erased when the declaring scope closes (a `switch` body too), never by `leave_to` or `ret`. Exits generated at a `return` in a loop and moved into a landing keep the state of the `return`.
2. The rows of T-P part A, and no others. A shape Part L does not have (an array member of structures or rows, a matrix) in a frozen local is an internal error, never `write`.
3. The `internal` rows in front of the freeze's `exhale`s, each with its own text; the const share one named constant.
4. **The switch body:** as the record's item 2 says (the advisor ruled on it: my message names the option).
5. **The message** "writes to the `const` object `x`" (item 13): the text of a store's `permission` row when the store's root is a frozen local (`&x` under `ElemAddr`/`MemberAddr`/a conversion that the VIR does not show), instead of today's; category and line unchanged; stores through a pointer whose root is not known keep today's text. No text changes for a program without a frozen local.
6. `selftest_cases105.inc`: the cases of briefing 1's Step 3 and il-analyst-V's list (`$S/il-analyst-v-report-1.md` when it stands); `il-analyst-l/probes/` has programs for the jumps.
7. `$S/part-l-rows.md`: the emitted text, one block per form, before and after the freeze, each way out, a landing, a loop over a frozen array: exact texts (the lint-owner and the auditors build on it). As soon as the first form stands, write it and say so in your state file; do not wait for the last.
**Until edg-backend's Step C stands** nothing sets the fields from C source: work with self-test cases built through the builder. When it stands: `cl.c` against `cl_frozen.vpr`, difference by difference.
**Proof:** the build; the self-test's 5,367 and 1,684 cases with byte-identical files against `$S/base/st` for every old case; a regeneration (hook, no Silicon) of the programs without a frozen local, byte-identical (edg-backend's tools; one regeneration at a time on this machine: ask his state file).
Report 1: `$S/il-analyst-l-b-report-1.md`.

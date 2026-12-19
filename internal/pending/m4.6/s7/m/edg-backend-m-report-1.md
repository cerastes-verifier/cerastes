# edg-backend-m report 1 (design phase)

**Outcome.** Design written: `$S/design-m-encoder.md` (all claims tagged [R]/[I] with file:line). No edit of `src/`; no process of mine is running. The
VIR-side design (`$S/design-m-vir.md`) did not exist when I finished, so the split (section 3) is a recommendation; its state file's lean (a synthetic
read-range atom over `argv`, amount `write / 2`) fits it. Probes ran on a private COPY of the tip's `build/cerastes` and `cerastes-fe`
(`$S/edg-backend-m/bin/`; frozen/base was not ready), forms in `$S/edg-backend-m/p/forms/` (85 files, both modes, outputs `p/forms.out`), pins in `p/pins/`.

**The rule.** The entry is the global-namespace `main` (the test `set_entry` already makes, `encode.cpp:44410`), not `static` in C, returning plain `int`,
with exactly two parameters: plain `int` (`const` allowed at top level) and `char **` (pointer to unqualified pointer to unqualified plain `char`;
`char *argv[]`, `char **const`, typedefs and unnamed parameters accepted), no array bound, no cerastes marker, no default argument. Parameterless `main`
takes today's path unchanged. Every other parameter list of the global `main` (also on a bodiless declaration) is refused, tag `unsupported_declaration`,
at the declaration's line; the tag's own text takes a `%s`, so no `diagnostics.def` edit and no new tag. Texts and the per-form verdict table: design section 1.
Code: one `check_main_parameters` called at the end of `check_signature`'s marker block (`encode.cpp:6940`), a `main_entry_form_` set, and `set_entry`'s
condition (`params.empty() || main_entry_form_.count(r)`), plus a sentence or two in `internal/encoding.md`. Backstop (check.cpp `entry()`): section 5.

**Findings for the orchestrator.**
1. Today a `main` with parameters is an ordinary function and VERIFIES (no `program_start`); `k01` (`CERASTES_OWNING char **argv`) is accepted today and
   must be refused by the new rule (an `owning` `argv` would add an `Owns` atom to the entry's `requires`).
2. Category mismatches with the test-mutator's pre-registered `expect:` lines (base probes, `$S/edg-backend-m/ver.sh`): the load row of a loaded pointer
   reports **`lifetime`**, not `permission`: `main_args_pass_load.c` on the base prints `L14 lifetime` (helper) and `L21 permission` (call; passes after the change);
   after the change the helper's L14 stays `lifetime`. The same for `main_args_global_reload_other.c` (predicted `lifetime` at the reload). `argv[0][0]` fails
   THREE rows in the S61 fixture (`s61_e_main_argvlive_read_fail.vpr`: lifetime use row L114, bound L115, permission L116), the test pre-registers two.
   The `expect:` lines are test-mutator-m's (rule 12 allows a first-run correction with the reason in the header).
3. Pins: `strlen(argv[1])`, `strlen(s)` with `s = argv[1]` and a cast of `argv` are all refused today (`string` tag, `unsupported_expression`) and stay so;
   `argv` to a `reads_range(argv, n)` callee verifies after (call), the callee's own load of `argv[i]` fails fail-closed; a pointer stored in a global/struct and
   reloaded in another function fails the reload's load row; `argv++` then `argv[0]` verifies under `argc > 1` (generic stepped-range path already verifies today).
4. Decisions wanted: (a) the synthetic atom lives in lowering, not the encoder (recommended); (b) bodiless foreign-parameter `main` refused or not; (c) whether
   program_start should also give `argc < INT_MAX` (test-mutator finding 1: `argc + 1` overflows; I did not add anything, the record says `0 <= argc`).
5. Deviations (refused here, home M8, not in item 17): array bound, default argument, marker on a parameter, C `static main` with parameters, non-`int` result
   with parameters. Acceptances beyond the two spelled forms (same function type): typedefs, `const int argc`, `char **const argv`, `argv[const]`, unnamed.

State: `$S/edg-backend-m-state.md`. Waiting for `$S/go-m.md`.

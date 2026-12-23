# M5b: the EDG fork (the upstream merge, commits Q and R, the owed fork rules) and the pin move

For M5b's sessions (`.claude/plans/m5b-edg-fork.md`) and for the planning of the pin move. The older notes on
M5b are `internal/notes/m5.md` lines 87 to 157 and 216 to 251 and `internal/notes/side-sessions.md` lines 59 to
122; M5b's sessions do not edit those files (the unmerged branch `m4.7` changed `m5.md`): what they learn goes here.

**Sections.** "The planning's facts" (below, written 2026-12-22). The sessions fill the rest: "What upstream
changed for cerastes" (table T-U), "What the pin move changes" (Part E's lists), "Owed by the pin move", "What the
fork's events carry" (Part P: the chain of invocations, or the outermost one alone), "Open audit findings, with
homes".

## The planning's facts (2026-12-22/23; read only: nothing was built or run)

Fork code is cited at `c7c4769bca` (the fork's `cerastes`, pushed) in the clone
`/home/matt/Documents/cerastes/edg-compiler`. Upstream's tip was read by `git ls-remote` and GitHub's compare of
`7d987c9fcd...5f9fcbce53` (its file list stops at 300 files and is complete for `src/`). A cold reader checked the
cited lines of `attribute.h`, `attribute.c`, `macro.c`, `decls.c` and `error_msg.txt`; nobody checked the 50
commits' content beyond their subjects and file lists.

### F1. What upstream's 50 commits touch (2026-12-07 to 12-22)

- **Source files both sides changed since `7d987c9fcd`** (20, and `Changes`): `c_gen_be.c`, `class_decl.c`,
  `cmd_line.c`, `cp_gen_be.c`, `decl_spec.c`, `declarator.c`, `decls.c`, `decls.h`, `expr.c`, `exprutil.c`, `il.c`,
  `il.h`, `il_def.h`, `il_display.c`, `interpret.c`, `lower_il.c`, `overload.c`, `statements.c`, `symbol_tbl.c`,
  `templates.c`. A conflict is likely in some of them; none was tried.
- **Changed by upstream only:** `cmd_line.h`, `disambig.c`, `exprutil.h`, `host_envir.h`, `ifc_modules_write.c`,
  `il_alloc.c`, `il_to_str.c`, `il_to_str.h`, `lexical.c`, `lower_init.c`, `overload.h`, `pragma.c`, `types.c`,
  `types.h`, `walk_entry.h`, one `pending_changes` note.
- **Changed by the fork only** (upstream did not touch them): `attribute.c`, `attribute.h`, `declarator.h`,
  `error_msg.txt`, `fe_init.c`, `fe_wrapup.c`, `scope_stk.c`, `scope_stk.h`, `symbol_tbl.h`, `templates.h`. Neither
  side changed `macro.c` or `preproc.c` (Parts P and I start on quiet files).
- **The test tools:** `dev_tools/bin/edgy` (+483 lines), `tests/.edgy`, `CMakePresets.json`, `cmake/macro-conf`,
  the workflows, and `tests/expectations` (inheritance of configurations and expectations: `e9ab5f8d5f`,
  `afa3a1f45d`; new macro configurations that CI never built: `cb9b7b6ac5`; `5f9fcbce53` updates the expectations
  of the non-standard configurations). The box tools `run.sh` and `cmp_run.py` were written before these.

### F2. Upstream commits cerastes will meet (by subject; none read in full)

| Commit | Subject | Why it is listed |
|---|---|---|
| `286277e217` | Reject unsafe multilevel pointer qualification conversions [GH #662] | programs accepted today are refused: tests and pages may flip to an EDG error |
| `dba3b930f3` | Make subscripting an array prvalue or xvalue produce an xvalue [GH #430, #440] | the IL's value category of a subscript |
| `9677c87d32` | Generate auto casts to non-class types as written [GH #635] | `auto(x)` casts in the IL |
| `0ab92500fd` | Clear the statement start position when no statement was added [GH #674] | positions: errors point at source lines (invariant 7) |
| `09b7f51abd`, `6c5d71dffc` | the saved logical character count; splice white space after a later position conversion [GH #681, #680] | `lexical.c`: columns and positions around line splices, which record 0074 item 18's rules read |
| `b99e5427e6` | Quadratic time adding pragmas to a function scope [GH #703] | pragmas in a function scope (ghost statements and `#pragma` live there) |
| `5ab4e3931f`, `6def11fe3b`, `cec8742746` | constexpr storage reuse; skipped destructor calls; a constexpr temporary with a destructor [GH #682, #656, #668] | `interpret.c`, where the fork's `RAF_NO_CONSTANT_EVALUATION` check lives |
| `752842c70c`, `06d634f299`, `95ef1c1b1e`, `c132a6f600`, `0e4552feea`, `17ff22e4f7` | pack expansions, type-transforming builtins, alias template packs, dependent `decltype`, concepts across units | templates: M5a's prototype IL |

The 150 commits of the 12-06 merge are in `internal/notes/m5.md` (lines 87 to 157) and
`internal/notes/side-sessions.md`: `e88c89dc43` (expansion statements; the three mismatches), `688bc21c9d`,
`5177d83d23` (record 0018), `8433d662c4`, `#pragma GCC diagnostic` accepted.

### F3. Commit Q's sites

- `attribute.h` 419 to 456: `RAF_ENTITY_ATTACHED` 0x1, `RAF_MUST_MATCH` 0x2, `RAF_NO_CONSTANT_EVALUATION` 0x4,
  `RAF_TYPEDEF_FUNCTION_TYPE` 0x8; 0x10 is free.
- `attach_decl_attributes_to_entity`, `decls.c` 771 to 822. Lines 789 to 807: an explicit specialization of a
  member template of a class template does not reach `reconcile_must_match_attributes`; the attributes come in two
  lists, `dps->id_attributes` and `dps->prefix_attributes`.
- `reconcile_must_match_attributes`, `attribute.c` 4769 to 4868.
- `first_decl`: `decls.c` 316 and 7806 to 10416; `first_decl_of_predeclared_entity` at 10416.
- Messages: `ec_attr_must_also_appear_in_first_declaration` (`error_msg.txt` 1928),
  `ec_bad_attribute_template_substitution` (1949).
- cerastes's side: `src/backend/register_attributes.cpp` 62 to 67 (the gap's comment), rows 100 and 101
  (`predicate`, `pure`: `RAF_ENTITY_ATTACHED | RAF_NO_CONSTANT_EVALUATION`).

### F4. The owed parts' sites

- **P.** `macro.c`: the `_Pragma` operator 6303 to 6321 (`if (macro_depth > 1)` at 6308 leaves it an identifier;
  `scan_pragma_operator` is called at 6317 and defined at 2827 to 2899); Microsoft's `__pragma` 6322 to 6340;
  `counter_macro_symbol` 6341 to 6347 (`counter_macro_number += 1` at 6347, the only increment).
  `RECORD_MACRO_INVOCATIONS`: `lexical.c` 5144, 5349, 9161, 9169; `macro_context` appears 12 times in `lexical.c`
  and 21 times in `macro.c`. Whether cerastes's configuration (decision 0002) can enable it was not checked.
  cerastes's side: `src/backend/pp_scan.cpp` (record 0074 item 18).
- **A.** `spec_only_attribute_stands_alone`, `decls.c` 21581 to 21612; its call 21652 to 21660; the
  `static_assert` branch there refuses only registered attributes (the cold reader: 21658 to 21669).
- **I.** `scan_if_expr`, `preproc.c` 460 to 491, calls `scan_pp_expression` (`expr.c` 54069). `preproc.c` 2312 to
  2342 are `#embed`'s `limit` and `offset` checks, not `#if`. The overflow codes are set in `folding.c` (the cold
  reader names 388, 3066 and 3625; not checked). The driver's lists: `src/driver/verify_main.cpp` 593 to 642
  (`--diag_error=`).
- **O.** `internal/pending/m4.5f3/s2/reports/edg-fork-report-4.md` §5: options P (built) and Q;
  `select_best_candidate_functions` in `overload.c`, about eight sites, 50 to 80 lines and about ten tests; the
  probes `b5a`, `b5b`, `b5c`. The cold read's addition (a mixed set named as an argument) is reasoned from the
  language rules, not run.
- **R.** `src/backend/annotation_checks.cpp` 859 to 893 (`annotation_substitution_error`, today's only net); the
  three tests `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp` and the page
  example `doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp`.

### The machines and the tools at the planning

- **The box** (02:17Z, 2026-12-23): load 64, 218 GB free memory, 487 GB free disk; S16's `s16-check` was running.
  Lanes there: `~/cerastes-e1e2`, `~/cerastes-m4.5d1`, `~/cerastes-m4.7`, `~/cerastes-s16`, `~/cerastes-s8`,
  `~/cerastes-vlibc-shim` (none is M5b's). Images: `ghcr.io/edgcpp/dev-env:latest` (4.39 GB),
  `cerastes-e1d:26.04`. `~/cerastes-edg-suites` of the 12-06 session is gone.
- **This workstation:** docker is installed with no image; 32 threads, 58 GB. `gh` is not logged in (upstream is
  public: `git ls-remote https://github.com/edgcpp/compiler refs/heads/main`).
- **Every tool of `internal/pending/m4.5f3/s2/tools/fork/` names `/home/mborland` paths** (the old computer):
  copies only.
- **The 32-bit gap** (the 12-06 box session): the fork's `GH-*` tests have no expectations for `edg_x86_32` (15
  mismatches at the pin of that day) and `edg_x86_32_cp` (71). The owner, question 1003: measured once, no
  override files.
- **Merges never audited as merges:** `6cd339c21f` (upstream, 12-06; five conflicts), `53fc340af0`, `f60b5cabed`
  (the ghost series), `c7c4769bca` (the typedef series). `git show --remerge-diff` works here (git 2.53.0).

# edg-backend-g report 1 (M4.5f3 session 3, Part G reader): items 1 to 6 built; item 7 (proofs) not run

Written 2026-12-11. Nothing running (the lint-owner's `lintcmp.py` processes are not mine). Tree build green (`flock ... cmake --build build/cmake`). Files changed (uncommitted, working tree):
`src/backend/encode.cpp`, `src/backend/annotation_checks.cpp`, `src/backend/annotation_checks.h`, `src/backend/diagnostics.def` (comment), `src/backend/register_attributes.cpp` (comment), `internal/encoding.md`
(Part G section). `include/cerastes.h` not touched. Formatted with the pinned clang-format (`--dry-run -Werror` clean on the five C++ files); `scripts/format.sh` not run.

## Outcome
- **Reader (briefing items 1 to 3) [R: encode.cpp]:** `ghost_declaration` / `ghost_init_statement` / `ghost_marked_statement` / `ghost_value`; `variable()` answers a ghost `Local` only in a `check`, a ghost value and a loop invariant;
  `list_derefs_stmt` has the two ghost arms; item 17: a getter application in `cx_.check_clause` (a `check` and a ghost value), its instance pointer must be a non-address-taken pointer `Local`.
- **Sweep both ways, SF2, N4 (item 4) [R: annotation_checks.cpp]:** step 1 before the encoder in every mode (`refuse_ghost_code` = `refuse_misplaced_ghost_code` + `check_ghost_references`); step 2 after the
  encoder (`sweep_unread_ghost_code`, exported in annotation_checks.h, called at the end of `Encoder::run`); ghost values are exempt from `spec_call_in_code` and scanned (`annotation_side_effect`).
- **Item 5:** a `goto`/`case` past a ghost local is refused by the existing VIR rules at the jump (see below).
- **Item 6:** `internal/encoding.md`, new section "Ghost locals and ghost assignments (... Part G: as built)".

## Evidence [R: commands run this session]
Private harness (outside the tree): `build/m4.5f3/s3/edg-backend-g/battery.py` runs the test-mutator's 74 drafts (`build/m4.5f3/s3/test-mutator/g/tests`, 143 file/mode runs) through `build/cerastes verify`
and compares with the pre-registered header; `--silicon` runs Silicon serially (1 verifier at a time).
- No-Silicon pass, tree binaries: 116 ok / 27 differ (`battery5.out`). All 27 are one of: EDG's own errors reported by number (1835, 3617, 3620, 3621, 3622, 3627, 3628: the harness spells them
  `spec_only_*`; same lines as pre-registered), or the wrong pre-registrations listed below.
- Silicon pass over all drafts (`battery4.out`, serial, 112 ok / 31 differ before the last small change): every `verified` draft verifies, every `error X @ L` draft gives that error at that line, in C23 and C++20,
  except the pre-registrations below. Includes sequences (`ghost_seq_*`, `ghost_loop_prefix`), getters in a `check`/initializer/assignment, and the held row (`permission`).
- Part E pins with the tree binary: `ghost_e_global.c`, `ghost_e_lemma.c`, `ghost_e_lemma_call.c` (both lines, L11 and L15) match; `ghost_e_macro_define.c` is a `frontend-error` test (my harness does not model it).
- Audit E's probes (`audit-e/`: u01 (sizeof, `_Generic`, `({})`), u02 (`if constexpr`), k01/k03 to k07/k09, a01, a04, a06) are each refused with `ghost` and the place text (a01 also keeps
  `statement_expression_in_annotation`); `l01` lemma local, `p02` pure/predicate bodies refused; `p07`, `p12` (constexpr, lambda) are EDG's #3622 first.
- My own probes (`probes/`): char/short/long long/unsigned types, `auto`, C++ `int d(3)`/`int e{4}`, shadowing, a ghost in `if`, in a `switch` case's block, in a loop body, a ghost in a loop invariant, `short` narrowing (`conversion`),
  a ghost named by `decreases` (refused), a ghost as the trailing argument of `cerastes_forall` (accepted: see Questions).
- Reverse sweep (4 (b) second half, (c)): **no program that EDG accepts reaches it** (the fork's name check refuses every such name first). Tested in a private build whose `mark_ghost_values()` call is removed
  (`mkbin_noref.sh`): every `g` in a ghost statement is then reported "a reference to a spec-only variable from code that is not ghost code" at its own position (`ghost_int_chain.c` L14, L15). It also fired for
  the `typeof` copies of the sequence macros before I made `mark_ghost_values` run before `mark_typeof_copies` (so the marking is exercised by `ghost_seq_*`).
- Walk mode: `scripts/cerastes-fe.sh --c23 --cerastes_walk <ghost file>` refuses each placed ghost statement ("ghost code is read only by `cerastes verify`"): a mode with no encoder reads nothing.

## New refusals (tag `ghost` unless stated; message essentials) [all in encode.cpp or annotation_checks.cpp]
1. ghost local: another function; more than one entity; not a direct child of a braced, non-generated block ("not in a `for`'s initialization, a condition or an unbraced body"); an attribute of its own; a storage
   class / qualifier / `constexpr` / asm label; any type but an integer (not `bool`, enumeration, bit-precise) or `cerastes_seq(T)` ("every other type is M8"); no initializer / an initializer kind other than
   `dik_expression`, `dik_constant` (the sequence type's own refusals keep tag `sequence`).
2. ghost statement: not a simple assignment `g = e` (a compound assignment, `++`, `--`, anything else) [IL-level, before the encoder]; a lemma call ("built with M4.5f3 Part L") [IL-level]; assignment to anything
   but a ghost local; to a ghost local not declared in this function; a value that is itself an assignment/increment/decrement (chained) [IL-level, before the scan].
3. a ghost local named outside a `check`, a ghost value or a loop invariant (contract, `decreases`, quantifier function, `pure` body, `old`, folded constant): "named where only a `check`, a ghost statement or a loop invariant may name one".
4. place text: "ghost code that does not stand as a statement directly in a braced block of the body of a function (...)" for every spec-only variable/marked statement that is not placed (SF2 and N4: chosen by what it
   is, not by `enclosing_routine`); global text only for a variable whose parent scope is file/namespace; lemma text for spec-only routines (Part L); "a function body that `cerastes verify` does not read" for a placed
   entity the reader never met; "a reference to ... from code that is not ghost code" for the reverse sweep; getter instance argument ("no pointer variable whose address is not taken ... record 0074 item 17", `unsupported_annotation`).
5. A ghost value that is a side effect, a `throw`, `new`/`delete`: `annotation_side_effect` (the existing scan owns it).

## Pre-registrations that disagree with the build (the test-mutator / orchestrator decide; none edited by me)
- `ghost_goto_past_local.c` (`error check @ L19`) and `ghost_switch_past_local.c` (`error check @ L19`): the program is **refused at the jump**, `rejected cerastes-unsupported_statement @ L14` and `@ L18`
  ("a goto to "done" that jumps past the declaration of "g"", "a case label that jumps over the declaration of "g"", the existing VIR rules, decision 0012; record 0074 item 15 allows a refusal).
- `ghost_reject_throw.cpp`: `cerastes-annotation_side_effect @ L12` ("a throw expression": the existing scan owns the form), not `cerastes-ghost`.
- `ghost_reject_two_declarators.c`: EDG's own error #3617 (at L12) comes first; the back end is never reached.
- `ghost_getter_check_not_held.c`, `ghost_getter_init_not_held.c`: besides `permission @ L68` there is `lifetime @ L67`, from the test's own `(void)p;` on a pointer parameter with no contract (the second error is
  the test's wiring, not the getter row).
- `ghost_reject_init_assign/incr.c`: `annotation_side_effect` as pre-registered (matches now).
- The `spec_only_*` tag spellings: my harness prints EDG's numbers (1835 bad_form L13, 3617, 3620, 3621, 3622, 3627, 3628); confirm the harness's table maps them to the pre-registered names.

## Questions / notes for the orchestrator
1. **Deviation (as briefed):** ghost locals are narrower than item 15's "integer": no `bool`, no enumeration, no bit-precise integer (home M8).
2. A ghost local as the trailing argument of `cerastes_forall(f, a, n, g)` is accepted (VIR does not refuse it; the argument is read once outside the quantifier). The il-analyst's G5 said "refused under a quantifier":
   this is the il-analyst's call whether the Viper is right; the Silicon verdict was not run on it (probes/a11).
3. Run mode: a run that does not verify (`--cerastes_walk`, `scripts/cerastes-fe.sh`) refuses all placed ghost code. If a walker golden test of ghost code is wanted, the sweep's non-verify branch needs a decision.
4. Audit E's findings: SF2 and N4 are done as above; finding 1 (a pin with a ghost statement and local in a system header and a `--sys_include` header) is a test-mutator item: the encoder refuses a header
   function's ghost statement itself ("not a simple assignment" when the body is read, else the unread text); finding 5 (a lemma's ghost statement reported twice) is now one report per lemma plus the lemma's own: not re-checked.
5. `include/cerastes.h` needed no edit; `driver is_cerastes_name` lacks `ghost` (audit note 3, fail-closed, left).
6. Proofs (item 7: `vprdiff` against `base/vpr`, `cmpwalk.py` against `base/walk`, `rejections.py --base`, `rejtexts.py`, `--check-headers`) are for a frozen build you name; my changes touch no path an existing program takes
   (`variable()` guard fires on ghost `Var`s only; `declaration`/`init_statement`/`statement` branch on `variable_is_spec_only`/`attributes_are_spec_only`; the getter refusal text changed, and a getter in a `check` is read now).
   The refusal TEXT of `ghost` changed (no "Part G" promise): `rejtexts.py` will show the `ghost_e_*` pins and `pred_seq_reject_check_getter.c` (retired) only.

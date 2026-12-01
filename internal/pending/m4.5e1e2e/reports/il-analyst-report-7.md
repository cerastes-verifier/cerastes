# il-analyst report 7 (instance 5): il120's proof, the guarded-range backstop (il121), the encoder's split against the table

2026-12-01. Nothing committed. Lane `il` used (shipped by me: il120, then il121); it ends on **il121, HEAD e517be42dd, `git status --short` empty, built, check.cpp restored after the mutations** (extra ignored build dirs of mine: build/e1e2e-il-il120*, -il121*, -mut-m1/m2/m3*, -chk). The directories edg-backend left (e1e2e-lm-f1, e1e2e-a3e4, e1e2e-e2e3) are untouched.

## SNAPSHOT TO JOIN: refs/tmp/e1e2e-il121 = e517be42ddc9b711d8d04741dc96a061a1768311 (src/vir + src/viper). VIR_CASES_MIN = 3618 (was 3351; the lowering count is unchanged from il110: this sub-step added only rejection cases, 584 now; check.sh does not pin the rejection count).
Keep copies: build/m4.5e1e2e/{check,lower}.keep.il121, cases38.keep.il121.

## Step 1: il120's proof (the il120 tree shipped to lane `il`)
| condition | result |
|---|---|
| (a) Mac compile + format | done (report 6); `scripts/format.sh --check` run by me over the whole tree at il120's tree and again at il121's: **"format.sh: 94 files conform"** both times. (edg-backend's report of a check.cpp failure was not reproduced; I had run the pinned clang-format over check.cpp after my last edit. I cannot tell which state it saw.) |
| (b) self-test | il120: **3,618 lowering cases written, 582 + 1 rejection cases, 1 problem**: the new rc case `e1e2f_rej_wmat_contract_read_through_a_pointer`, whose fragment I had guessed by reading, and the guess was wrong. Emitted: `got 2: an element read in a contract of an array member whose structure is not a pointer parameter, a global or, in an `ensures`, the result, reached by members alone, or whose elements are structures or arrays, through a heap read (decision 0064 item 15, question 348: a structure whose array member holds structures or arrays is not accepted here)`. I changed the case's FRAGMENT (not the code) to "an element read in a contract of an array member whose structure is not a pointer parameter" (check.cpp ~4751). **Row 10 of report 6's table is corrected accordingly**: the text for `p[e].m[j][l]` in a contract is that one (not 4817's), a text that talks of a heap read and question 348, which is misleading for this form; I left it (a text-only change would be cheap if you want it). il121: **3,618 / 584 / 0 problems** (`build/e1e2e-il-il121.out`, 0 FAIL lines). |
| (c) rejection cases I touched | no existing rc's expected text changed; all pass at il121 (0 problems). The new ones pass (below). No Silicon run: no Viper case is new or changed. |
| (d) outputs byte-identical to il110's | **yes**: `diff` of the sha256 lists of build/e1e2e-il-il110 (7,236 files) and build/e1e2e-il-il120 and -il121 (7,236 files each) is empty for both. |
| (e) mutations (lane il, each rebuilt and run, then check.cpp restored) | **m1** `range_atom_operands`' struct condition (`!element_arrays_direct_scalars(...)`) made `false`: 1 problem, `e1e2c1_rej_range_over_a_struct_with_an_array_member` ("expected ... got 0": with that refusal removed, check.cpp has NO other diagnostic for a range over a structure with a matrix member, so the encoder's rejection is the only line in front of lowering for it). **m2** `automatic_array_reason`'s depth-3 test made `false`: 3 problems, `arr_store_rej_global_array_of_arrays`, `e1e2e_rej_matrix_global_depth3`, `e1e2e_rej_depth4_local`. **m3** the new backstop (below) disabled: 2 problems, both new cases. |

## Step 2: the backstop for a range atom under a guard (question 397), il121
check.cpp `range_sites` (new block before `const PlaceKey pa`): for a range atom (`owns_range`/`reads_range`) with `!a.guards.empty()` whose base pointer is a matrix-row parameter (`matrix_param_type`) or a pointer to a structure with `!element_arrays_direct_scalars` (a matrix member, an array member of structures), `err(a.atom->loc, "a range permission atom under a guard (`||` or `?:`) over the matrices of a row parameter or over structures with a matrix member (decision 0064 item 13, question 397: not built yet)")`. Refused by type, at the atom's line; a guard that reads memory still gets its own existing text. Behaviour changes only for a form the encoder already rejects (`unsupported_annotation`); the checker's diagnostic is `unsupported_expression`'s channel as for every check.cpp reason.
Cases (selftest_cases38.inc, after `e1e2f_rej_mprange_marker`): `e1e2f_rej_mprange_guarded` (`void f(int (*a)[2][3], int n) requires(n == 0 || owns_range(a, n)) ensures(same)`) and `e1e2f_rej_mprange_guarded_over_structures_with_a_matrix_member` (`struct W {int n; int m[2][3];}`, `requires(z == 0 || owns_range(p, n))`). Both pass at il121. Mutation m3 above makes both fail. **Not covered:** the `?:` arm form has no case of its own (the check is on `AtomSite::guards`; I tested only the `||` form and did NOT read contract_atoms to confirm that an arm of `?:` fills `guards` too: unproved), and `reads_range` has none (same code path; the atom kind is not tested).
(d) for this step: byte-identical, see the table.

## Step 3 (your instruction): nothing changed
Texts naming plan parts ("Part F", "Part D", "Part C2's slice 3") stay. For the handoff, my question 4: `row_whole_argument`'s GlobalAddr and MemberAddr branches (they would accept a cube global or member; unreachable while rows 1 and 3 refuse the declaration) and the unused `holds_matrix_range`. Also for the handoff, new from m1: check.cpp's line 2037 is the only checker refusal of a range over structures with a matrix member; the encoder's rejection is in front of it.

## Step 4: which of the 19 rows are now behind an encoder rejection (from edg-backend-report-10.md Part B, edg4's table and probes `build/m4.5e1e2e/e2e3/src/bn*.c`)
Probed and rejected by the encoder at the C line (both modes, exit 2, 0 s), so the check.cpp refusal is a backstop that C cannot reach:
| row | form | encoder's rejection |
|---|---|---|
| 1 | global or `static` local `int g[2][2][2]` (bn3, bn7, bn9 through a typedef) | `unsupported_type` |
| 2 | global or `static` local `struct W gv[2]` (bn4, bn8) | `unsupported_type` |
| 3 | cube member `struct K { int c[2][2][2]; }` (bn5) | `unsupported_declaration` |
| 4 | member array of structures with a matrix member `struct K { struct W w[2]; }` (bn6) | `unsupported_declaration` |
| 7 (cube literal only) | `(int[2][2][2]){...}` (bn10) | `unsupported_type` |
| 8 | `owns_range(p, n)` over `struct W *p` (bn2, L8) | `unsupported_annotation` at the atom |
| 9 | `p[e].m[j][l]` in CODE through `struct W *p` (bn2, L10 and L11) | `unsupported_expression` ("an element of a pointer to a structure with a leaf path of two index steps ... not built") |
Not probed in edg-backend's report 10 (so I cannot say; the record should not claim them): row 7's `(struct W[2]){...}` literal; row 10 (`p[e].m[j][l]` in a contract) and row 11 (in a loop invariant) (bn2's contract has the atom but no read of a cell, so only the atom was rejected; the code reads L10 and L11 were); rows 5 and 6 (local `struct W v[2]` with a cube or other member; matrix of structures: those rejections are older than the split); rows 12 to 19 (markers, `pure`, contract reads of rows, row addresses, matrix-row parameter misuse, whole-structure values, `owns_block` beside a range: the split does not touch them; row 18 and the encoder-only forms were already encoder-first per the record).
edg-backend's own finding 3 applies: the three closed positions' tags are `unsupported_type`, `unsupported_declaration`, `unsupported_annotation` (not all `unsupported_type`), as the table says.

## What did not run
`check.sh`, `run_tests.py`, any Silicon run (no Viper case is new or changed), the lint over il120/il121's output (the test-mutator's), a `?:` case for the backstop, a `reads_range` case for it. Lane `il` stays on il121 for audit A3's batch.

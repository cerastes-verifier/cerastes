# edg-backend-e report 1: question 747 is closed in all four trees; 11 tests (22 runs) need ENSURES(true), no rejection line changes

Marks: [R] read in code or output produced this session; [I] inferred.

## Outcome
- A call (or a conversion to a function pointer) of a function with no body here and no contract is `call_without_contract`, whether or not the run loop made its function early. [R]
- B1 (`a05b_static_table_noatom.c`) on the W build is refused: one error, `call_without_contract` at line 5. [R]
- `b2-wt` regeneration against `base1/vpr`: 13720 expected, 13698 written and byte-identical, 22 missing = 11 tests in 2 modes. Rejection record: 5309 runs, 7525 lines, identical to `base1/rejections.txt`. [R]
  `$S/edg-backend-e/regen2.log`, `rejections2.log`.
- The 11 tests (`tests/memory/`): `negative/range_struct_value_leaf_{array,arrstruct_pass,matrix,nested,pass}_past.c`, `negative/struct_member_array_struct_uninit.c`,
  `range_struct_value_leaves{,_array,_arrstruct,_matrix}.c`, `struct_member_array_struct_init.c`. `struct_array_owner_result.c` and `negative/reject_owning_field_bodiless_result.c` are unchanged. [R]

## The rule as built (`src/backend/encode.cpp`)
`callee_for_call`: `main` refused; reserved name rejected; then, for a callee without a verified body, `bodiless_callee_usable` (new, one place, one order: vlibc's trust and its redirection; else
`routine_has_contract`, else `call_without_contract`; template; redirection); then `function_of`, which gives the function it already has. The early return that skipped the tests is gone. [R]

## What counts as a contract (`routine_has_contract`, plus vlibc's trust)
| form | counts | record |
|---|---|---|
| `requires` or `ensures` on any declaration | yes | 0011 item 5, 0006 item 6 |
| declared not to return by the program | yes | 0015 item 4 |
| `owning` parameter | yes | 0040 item 3 |
| `owning` on the function (new here) | yes: it is `ensures(r == NULL \|\| owns_block(r))` | 0047 item 5 |
| contract in a library file trusted from vlibc | yes (`lib_trust`) | 0046 |
| `ref_to_uninit` on the function, alone | no: it needs a written `ensures` | 0047 item 5 |
| `ref_to_uninit`, `must_init` on a parameter | no: "A marker is not a contract by itself"; each needs an `owns(*p)` atom in `requires`, which counts | 0042 item 4 |
| `not_invalidating` | no: states no clause by itself | 0058 item 2 |
| `decreases` alone | no | 0011 item 5 |

`owning` on the function is read exactly as `apply_function_markers` reads it (`source_corresp.attributes`, registered, written by the program), so whatever counts also gives the clause. It merges across
declarations in both orders: probes `r2.c`, `r3.c` have the `ensures` in the Viper; `r1.c` (`int *`) and `r4.c` (struct) callers that drop the result are `leak` in Silicon. [R]
**A widening to test (test-mutator):** `CERASTES_OWNING int *make(void);` was `call_without_contract` before and is callable now. No existing test has it. I suggest a must-verify (result freed) and a must-fail (leak), invariant 2.
A marked declaration with no contract now reports two errors (the marker's own and `call_without_contract` at the call); no existing test has that shape.

**A marked callee and globals** (the briefing's question): a bodiless contract without an atom on `g` is trusted not to write `g`, marked or not (`w_global_contract_noatom.c` verified with `check(g == 1)` after the call;
`m_marker_contract2.c` likewise). A marked function needs an `owns(*p)` contract anyway, so it is the same case as a written contract. Existing trust, not changed here. [R]

## Other places that could give a caller a bodiless function
| place | answer |
|---|---|
| conversion to a function pointer (argument, local, member, global/static initializer) | one path, `callee_for_call` before `b_.fn_value`; refused without contract (`c_conv*.c`). The error's text says "the call to X" at a conversion, as the lazy path already did. [R] |
| overloaded operator (non-member) | `callee_for_call`; `o_operator.cpp` was accepted before, refused now [R] |
| constructor, destructor, member function | refused earlier (M7) (`o_ctor.cpp`) [R] |
| C++ dynamic initialization of a global | refused (`o_dyn_global.cpp`) [R] |
| template | refused (`o_template.cpp`) [R] |
| lemma call in ghost code | `callee_for_call`; a lemma without a body cannot be declared (EDG #3617, `g_ghost.c`) and the run loop refuses one [R/I] |
| `pure` function, getter, quantifier function | need a verified body (`pure_function_rules`; `g_pure.c`) [R] |
| predicate instance in a bodiless contract | refused (`g_pred.c`) [R] |
| plain function in a `check` or contract | `call_in_annotation` (`g_checkcall.c`) [R] |
| heap views (`malloc` family) | vlibc trust only (`heap_routine_usable`) [R, read] |
| `(int *)f()` with a `void *` result | `callee_for_call` [R, read] |

## Trees and files
- `b2-wt`, `$W`, `side722`, `sidestr`: `routine_has_contract`, `bodiless_callee_usable` and `callee_for_call` are byte-identical (md5 of the extracted text); all four built. `$W`'s only change is this. [R]
- Diff for the commit of its own: `$S/edg-backend-e/b747.diff` (against `b0b4fb58`); `patch --dry-run` applies it to `main`'s `encode.cpp` (offset -1843). Not built on `main` alone. [R]
- **S3 (side722 only, the grants commit):** `$S/edg-backend-e/side722-s3-text.diff` (on top of 747). When the signature of the callee (or of the pointer's type) does not lead to the type, the text says
  "has no body here and whose contract leads to a pointer to `T`" (or "a function type whose contract leads to a pointer to `T`"); otherwise the old text. Checked on a02, a02c, a10 (new) and a01, a01c, b01 (old).
  clang-format applied to side722's `encode.cpp`; `format.sh --check` conforms in all four trees. The second branch (through a pointer) has no probe of its own. [R]
- `$W` with the first version of the fix (before the `owning` correction, which only refuses less): regeneration of the whole `$W` suite, 14029 expected, missing only the same old helpers (then 12 tests); rejections
  5452 runs, only `reject_owning_field_bodiless_result.c` mismatched (which the correction restores). Not rerun on `$W` after the correction. [R]

## Not run
`run_tests.py`, the lints, the VIR self-test, Silicon on the suite. No processes of mine are left.

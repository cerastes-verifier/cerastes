# edg-backend-2, report 1: Part H2 (record 0076 item 27) built and frozen, 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred.

## Outcome

Item 27 is built as written (with the orchestrator's correction of its first sentence). Patch `S/edg-backend-2/h2.patch` against 7a1b1e9090, binaries `S/frozen/h2` (README, SHA256SUMS, h2.patch). The tree is `S/h2-wt`; keep it (its `include/` is compiled in). Audit H2 next. **The proofs are not run.**

[R] `format.sh --check` clean, build without warnings.

## Decisions for you

1. **`own_text_structure_member_own_contract.c` (test-mutator-2) expects `rejected`; the record's corrected first sentence accepts it.** The header declares only the structure with the `owning` member; no atom or marker of a header's contract covers it; only the `.c` file's own `owns(*h)` does. Built as the record says: the run reaches Silicon (both modes) [R]. Recommended: keep the code, make the draft a must-verify or drop it (item 29 trusts a `.c` file's own contract). The other way is to judge the member marker under any contract: then that sentence of the record changes.
2. **A header macro that holds the `*` is refused over the file's own structure.** `#define OWNS_ALL(p) CERASTES_REQUIRES(cerastes_owns(*p))` invoked in the `.c` file: the argument `*p` has its `*` in the header, so it is judged as the header's [R: `probe/owm`]. The record's example, `cerastes_owns_block(p)`, is accepted [R]. The same for a header macro holding `CERASTES_OWNING` written on the file's own parameter [I]. Fails closed; recommended: keep, a line on the page or M8.
3. **The accepted list, read from the record's three words** (your call whether 0076 names them): a truth test (`p`, `!p`, `&&`, `||`, `?:`) is a comparison with null; `&p`, a decay of an array of pointers, a read of a cell that holds a pointer (`*pp`, `pp[i]`), a conversion that changes only qualifiers, a cast of a null pointer constant and the `cerastes_old` idioms are copies.
4. **An owning global is covered** (not in item 27's "parameter, result or member"): `cerastes_owns(g)` of an `owning` global carries `owns_block(g)` (record 0054 item 5), so the walk goes through `g`'s pointee. Base accepts `probe/g`, H2 refuses it [R].

## Results [R]

- **Drafts** (`S/edg-backend-2/drafts.py`, no-prover hook): 29 files, 49 runs, 47 as expected; the 2 others are decision 1. Each refusal is one line, at the definition, once for a type.
- **Corpus** (`S/edg-backend-2/corpus.py`, `corpus.list`: the 138 files plus the predecessor's 24; `corpus2.log`): 278 runs: 70 `verified` and 30 `error` runs reach Silicon; 174 `rejected` runs print the baseline's raw text; 2 have no baseline text (`system_route_rejected.c`), compared by hand with `frozen/base`: identical; 2 flip, exactly `contract_incomplete_in_header.c` and its `_requires` twin (question 1730), whose changed drafts pass.
- **Probes** (`S/edg-backend-2/probe/`): accepted: `p != NULL`, `p != (void *)0`, `nullptr`, `p != 0`, truth tests, `cerastes_old(b->p)` of a pointer member (C and C++), `cerastes::old`, a getter with `cerastes_old_value`, a header array with its bound, a bound given by a private header. Refused: a bound given by the primary file's `extern` or initializer.
- **Not run:** regeneration, self-test files, rejections over the tree, lint, `run_tests.py`, `check.sh`, `run_contracts.py`, `--selftest`, cost measurements.

## Facts found

- **"Passed to a specification function" has no accepted case today.** A `pure` or quantifier function takes no pointer to a structure (M8), and a getter's instance argument is a predicate application, which is refused [R: `probe/ok`]. The walk handles the case for when M8 lifts it.
- **A program's template is refused before this walk** (M5) [R: `probe/t`], so item 29's "a header's template that it instantiates over its own things" has no code. The M5 row owes it: without an exemption for the template arguments, this walk would refuse such instantiations.
- A structure completed through a header's template argument, and a member class defined outside its class, cannot reach the walk either (M5, M7) [R].
- `ref_to_uninit` and `must_init` demand a written `owns` atom, which is judged; a by-value structure parameter carries no implicit ownership of its `owning` members [R].

## What each reader accepts, by name

Anything not listed is refused where the text is a header's.

- **Types** (`held`; typerefs skipped): `tk_pointer` (a reference is the object), `tk_array`, `tk_class`/`struct`/`union`, `tk_ptr_to_member`, `tk_void`, `tk_integer`, `tk_float`, `tk_complex`, `tk_imaginary`, `tk_nullptr`, `tk_vector`, `tk_routine`.
- **Expressions** (`judge`): `enk_param_ref`, `field`, `variable`, `constant`, `routine`, `sizeof`, `alignof`, `datasizeof`, `type_operand`, `temp_init`, `object_lifetime`, `builtin_operation` (no pointer operand or result), `operation`.
- **Operators that take a pointer:** `eq`, `ne` (implicit conversions peeled); `land`, `lor`, `not`, `bool_cast`, `question`, `comma`, `address_of`, `reference_to`, `array_to_pointer`, `parens`, `lvalue`, `lvalue_adjust`, `class_rvalue_adjust`; `indirect`, `ref_indirect`, `subscript` only where the result is a pointer; `dot_field`, `dot_static`, `pm_field` (the object itself is judged); `cast`, `lvalue_cast`, `ref_cast` only qualification or a null constant.
- **Operators known and refusing a pointer:** `points_to_field`, `points_to_static`, `pm_points_to_field` (base); `negate`, `unary_plus`, `complement`, `real_part`, `imag_part`, `add`, `subtract`, `multiply`, `divide`, `remainder`, `padd`, `psubtract`, `pdiff`, `shiftl`, `shiftr`, `and`, `or`, `xor`, `gt`, `lt`, `ge`, `le`, `spaceship`, `gnu_min`, `gnu_max`, `noexcept`, `base_class_cast`, `derived_class_cast`.
- **Calls:** a program's `pure` function and `cerastes_forall`, `unfolding_`, `old_`, `old_value_`, `whole_`, `cerastes::old` take pointers; a predicate application, every other function of cerastes, and any other callee take none.
- **Constants:** `ck_address` (`abk_routine`, `variable`, `constant`, `temporary`, `label`), `ptr_to_member`, `aggregate`, `init_repeat`, `dynamic_init`, `integer`, `string`, `float`, `complex`, `imaginary`, `label_difference`, `designator`, `void`; the recorded `expr` of an unnamed constant is judged. **Initializations:** `dik_constant`, `nonconstant_aggregate`, `expression`, `class_result_via_ctor`, `constructor` (no pointer argument), `bitwise_copy`, `none`, `zero`. **Statements:** `stmk_block`, `return`, `empty`.
- **Atoms that cover:** `owns`, `reads` (the object; a pointer's cell only through an `owning` member or global), `owns_block`, `owns_vlibc_block`, `zeroed`, `owns_range`, `reads_range`, `string`, `owns_string` (the pointee).

## Code

`S/h2-wt`: `src/backend/encode.cpp` (+1080: the class `CompletedByThisFile` before `encode_contract`, one call at the end of `reject_private_names_in_contracts`, an opaque `enum class SpecFn;`), `internal/encoding.md`, `internal/il-inventory.md`. Item 8's walk, `contract_variable`, `array_of_integers` and common.md's functions are untouched; no `il_query` change (`variable_secondary_types` was there).

Counsel calls: none. I wrote `v.vpr` and `v.vpr.map` into W's root with a probe and removed them. No process of mine is left.

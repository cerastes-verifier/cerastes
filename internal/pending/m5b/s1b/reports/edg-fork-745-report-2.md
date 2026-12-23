# edg-fork-745, report 2: form (P) is built

## Outcome

- **Built and committed on `m5b-745`** (not pushed): `a12b846742` (the flag, the check, tests, `ext_intf.rst`, the
  pending-change note) and `b75a94617a` (one comment in `attribute.h`). Worktree clean; no process of mine running.
- **A contract before the completion is accepted and has the same argument tree as after it** (15 comparisons), with one
  exception found: C++ `*this` of a class that turns out to be **empty** (below). It fails closed.
- **No path to a constant evaluation found.** `constexpr` and `consteval` variadic functions applied to such a place are not
  evaluated (the `consteval` one would fail if it were). One attempt did exist in the code: C++ lvalue-to-rvalue
  conversion tries to fold an indirection with the interpreter; it is now skipped for these operands.
- **One gap in "no accepted program holds a never-completed operand", older than this change:** in `--microsoft_bugs` mode.
  Question for you below.
- No IL layout change.

## For cerastes

`RAF_INCOMPLETE_PLACE_OPERANDS` = `0x20`, macro `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`. Set it on `kContract` in
`src/backend/register_attributes.cpp` (`requires`, `ensures`, `decreases`); `check`, `invariant`, `fold`, `unfold` are not
entity-attached and cannot have it, so they keep today's error. Then move the pin and flip
`fn_type_contract_owns_incomplete.c`. Not tried: no cerastes build, so also not compiled with cerastes's flags.

## Where "never completed" is enforced

`check_incomplete_place_operands` (`attribute.c`) runs from `attribute_trans_unit_wrapup`: after the instantiations for C++
(each translation unit), from `fe_wrapup` for C (the primary unit, plus a new loop over secondary units).

| Case | Result | How checked |
|---|---|---|
| never completed: forward declaration, prototype tag, block-scope tag, member class | error at the operand | tests |
| errors elsewhere | the check still runs [I: wrapup is not skipped]; error limit or catastrophe: the run fails before it (`-e1`: rc 4) | probe |
| `-w`, `--diag_suppress`, `--diag_warning=70` | stays an error | probe |
| two C units, two C++ units, operand in the second | error | probe only, no test file |
| operand in a precompiled header, user of the PCH does not complete the type | error | probe only, no test file |
| the last two with the loop and the PCH registration removed | **accepted** (rc 0): both are needed | experiment, reverted |
| `--microsoft --microsoft_bugs`, direct operand of a flagged attribute | error | probe |
| the same mode, `sizeof(owns(*p))` in a flagged attribute, or an unflagged attribute | **accepted**, as on the parent code path | probe on HEAD |

The last row is MSVC's rule that an incomplete class lvalue may be passed to `...` unevaluated. **Question:** leave it (my
choice: decision 4, and cerastes does not use Microsoft mode [I]), or refuse it in flagged attributes too? The second needs a
"somewhere inside a flagged argument" mark beside the "directly in it" one, about 15 lines.

## What is accepted, narrower than the wording you gave

Only an **indirection** (unary `*`, or a use of a reference). A variable (`extern struct w v; owns(v)`) and an xvalue keep
the error. In C++ `?:` and `,` can be lvalues, so the check is on the node, not only on the value category.

## The empty class

Once a C++ class is complete and empty, an operand whose address can be evaluated (`*this`) becomes an empty constant whose
backing expression is the indirection; before the completion it stays the indirection. So the in-class declaration and an
outside one of an empty class's member do not match (error), which is a false mismatch. Parameters (`*p`) are not affected. C is
not affected. Test `GH-incomplete-place` case 16 pins it; documented in `ext_intf.rst` and `attribute.h`.

## Tests and proofs

`tests/tests/changes/`: `GH-incomplete-place-c-ok` (3 modes), `-c` (17 cases), `GH-incomplete-place-ok` (3 modes),
`GH-incomplete-place` (16 cases), recordings made with `$S/tools/edgyrun.py --record` (it reproduces the existing
recordings of `GH-first-decl*`; EDG's own harness was not run).

- On HEAD: all 39 cases pass with `cpfe`; the C++ ones also with `cpfe-cp`; the accepted ones also with code generation, and
  the generated C of both compiles.
- On the parent sources: 37 of 39 fail (the attributes are unknown there); the two that pass are "an unflagged attribute" and
  "outside an attribute", which are today's behaviour. The stronger proof: the accepted tests with the existing
  unflagged attributes (`r_pre`, `r_tpre`, `r_post`) fail on the parent with "incomplete type".
- Regression: the other `GH-*` tests that use the test attributes (138 files), compared with their recordings, give output
  **identical on HEAD and on the parent sources** (both show the same 3 failing cases and recording differences under this
  local tool; not examined).
- IL: `$S/745/ilcmp.py` (output `ilcmp.out`) compares the argument trees of "contract, then completion" with "completion,
  then contract": function, typedef, operators and nested calls, `**pp` and a cast, `const`/`volatile`, `_Atomic` and
  `restrict`, union, result, references, non-trivial class, in-class `*this` against outside: SAME. The empty `*this` pair is
  its negative control: DIFF.
- Must-match before/after, both orders, function and typedef: equal accepted, different refused (tests).

## Not tested

EDG's docker harness and its suites; `edg_x86_64_cp` expectations in `tests/expectations` (no difference seen with `cpfe-cp`);
modules; a configuration with `USE_CCTOR_TO_PASS_CLASS_TO_ELLIPSIS` (C++ keeps the error there, by an `#if`); test files for
PCH and several units.

`$S/745/upstream-section.md` is written (as 5.17; 5.16 is on `m4.7`'s copy of the document).

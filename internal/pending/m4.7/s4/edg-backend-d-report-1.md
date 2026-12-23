# edg-backend-d report 1 (M4.7 s4): strings in a contract type's contract, the encoder's half

## Outcome
Built and checked in `$S/sidestr`; nothing entered `$W`. 28 C programs in two modes (56 outcomes) all end as their headers say. Existing Viper is unchanged. The current side lint accepts the emitted Viper. **One existing test flips** (below).
No decision blocks me.

## Change [R] (`git -C $S/sidestr diff HEAD -- src/backend internal/encoding.md`)
- `src/backend/encode.cpp`: the fence in `read_type_contract` (and `mentions_string_spec`) is gone; `fn_designator` no longer refuses every implementer with a string; `write_dispatcher` passes the strings; new `check_implementer_strings`, called by
  `complete_fn_types`. Formatted with the pinned clang-format; build has 0 warnings.
- `internal/encoding.md`: one paragraph ("Strings in K's contract"), and the fence removed from "Fences". `il-inventory.md`: nothing new to record.

## How each pairing is made, and what stands behind it [R]
- **A call through K** is `call_arguments` with the dispatcher as callee, so `vir::string_params` of the dispatcher drives the existing `string_arguments` (unchanged): one `StrArg` per string parameter of K, its root read from the argument's shape, as at a direct call.
  Behind it: `check.cpp` `string_call_rules`; the lowering exhales every row of K's atom with the ghost it derives, so a wrong root can only make a proof fail.
- **In the dispatcher** (branches and trusted call): for each `j` of `string_params(callee)`, `StrArg{param j, OwnParam, formal j of the dispatcher}`; the same index for pointer and ghost by construction.
  Behind it: `FnRules::passes_strings` (il-analyst-c's) pins the count, `param`, the kind, the formal's index and type, and the atom's kind; the lint's new rule pins the same-parameter pairing in the text.
- **The subset rule** is judged at the completion point, not inside `fn_designator`: a conversion can happen while the function's or the type's contract is still being read (a designator named in a contract), where the atom list is incomplete. Reported at the
  function's first conversion to the type, `unsupported_expression`, naming the parameter and what the type gives there. `check.cpp` refuses the same behind it.
- Everything else that asks for a direct callee's string parameters (`vir::string_params` / `string_atom_of` in `call_arguments`, `string_arguments`, the lowering, `check.cpp`) reads the dispatcher's `Function`, so it sees K's. The literal-argument path too.

## Proof [R]
- `regen_vpr.py --only` over the `fnptr_*`, `string_*`, `str*` tests and examples: 1743 runs, 3486 `.vpr`/`.map` files, **all identical to `$S/base1/vpr`**, none missing (`edg-backend-d/regen.log`).
- Programs: `$S/edg-backend-d/progs/` (28, written by `edg-backend-d/gen.py`; headers in the test grammar, `twin:` naming the other program). Silicon logs `sil2/` (and `sil/` for the c23 runs of unchanged texts), refusals `hook2/`.
  - Verified: a comparison type given a loop function, a length-calling function and a declared-only one, called with literals, the caller's own strings (also `x + 1` and twice the same), arrays and a pointer local; a length type whose caller learns
    `strlen` of the string it passed (also `s + 1`); an upper-casing type over `cerastes_owns_string` whose caller reads terminator and length again; the callbacks in a structure member (Part C); a counted heap block, a walking pointer and a range parameter as
    roots; an implementer holding a literal; implementers with no string where the type has one; a global initializer.
  - Fail at their line: `function-type` with `postcondition` (wrong result, promises less about the length, cuts the string), with `permission` (takes the string for good, needs two characters); the caller's off-by-one `postcondition`; `out-of-bounds`
    (no terminator, past the end); freed buffer; null member `precondition`; three vacuity `check(false)`.
  - Refused (`unsupported_expression` at the conversion, both modes): `owns_string` where the type gives `string`, the reverse, a string on a parameter the type gives none, a declared-only implementer, a plain type. A refused unit that also calls through
    the pointer reports once, exit 2 (`misc/reject_with_call.c`).
- Lint: `sidestr/scripts/lint_viper.py` (sha256 `837d8e3960c26e00`, lint-owner-c's, still in progress) on 46 emitted files of these programs: clean (`lint.log`).
- Not run: `check.sh`, `run_tests.py`, the VIR self-test (my change is in the encoder only), `format.sh` as a whole.

## For the orchestrator
1. **Flip:** `tests/memory/negative/fnptr_ct_reject_string.c` (`expect: rejected cerastes-unsupported_annotation @ L9`) is now accepted and **verified** (c23 run, `misc/`; c++20 passes the front half only, Silicon not run). Record 0076 "Not built" covers it
   ("until the commit that builds item 5's last paragraph"). I changed no test. Its twin line `fnptr_ct_permissions.c` is unaffected.
2. `tests/memory/negative/fnptr_reject_designator_string.c` keeps its verdict, line and category; the message is new ("... on its parameter `s`, where the function type `unsigned long (const char *)` gives no string: M8, record 0076 item 5"), so a text
   comparison of rejections will differ there.
3. **Landing:** `$W/src/backend/encode.cpp` moved after my base (the other edg-backend added `reached_fn_types` / `signature_fn_types` just above `complete_fn_types`), so the plain patch (`edg-backend-d/str-enc.patch`) conflicts in one place.
   `edg-backend-d/str-enc-on-w.patch` is the three-way merge (both blocks kept): `git apply --check` passes on `$W`'s `encode.cpp` with sha256 `13bb17fac21eee0b`, and it passes `-fsyntax-only` against `$W`'s headers. Not built or run in `$W`.
   `str-encoding.patch` applies too. The `check.cpp`, self-test and lint halves (il-analyst-c, lint-owner-c) go in with it: without `check.cpp`'s `passes_strings` nothing stands behind the dispatcher's pairing.
4. **Limits met, all fail closed:**
   - Record 0075's pinned performance limit applies through a pointer too: a function with two or three calls with two strings each did not finish in 300 s (my first `str_buffers` and `str_own_params`); one call per function takes 20 to 70 s. A
     vacuity program with two such calls took 226 s. Tests made from these programs keep one call per function.
   - A freed buffer passed through K is `permission` (the row that reads the buffer for its terminator), not `lifetime`: record 0075's NEW-P, as at a direct call.
5. I rebuilt `sidestr/build/cerastes` once (formatting only) while my own batch was running; all outcomes match, and the other users of that directory should know the binary changed.

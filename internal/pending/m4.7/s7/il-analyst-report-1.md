# il-analyst report 1, M4.7 session 7: the survey for questions 824 and 828 (2026-12-24)

**Outcome.**
- **824r** (result-rooted blocks, Table S2's proposal) and **824** (the parameter-only rule): **no test, doc example or self-test case changes.** [R]
- **828v**, **all** (824r + 828v) and **828n** (the narrowing): **exactly one test changes**, `tests/memory/static_local_ext_live_no_output.c`, `verified` -> `rejected cerastes-unsupported_declaration` at L13, c23 and c++20. It is the positive side of record 0076 item 8. [R]
- **Invariant 1 reaches two more files:** that test is the `twin:` of two must-fail tests, and the harness requires a twin to be a positive test (`scripts/run_tests.py` `twin_problem`: "is not a positive test"). Flipping it needs their `twin:` lines changed too. [R]
- **No existing program's Viper changes in any setting**, and no self-test case changes kind. [R]

828r was dropped on your message and never measured. No verifier run used Silicon (all through the `silicon_timeout` hook, under `memrun` for the probes).

## How it was measured [R]
Prototype in `$S/s2-dev` (HEAD `6064d2edf2`, `CERASTES_S2=824|824r|828v|all|828n`; patch `$S/il-analyst/prototype.patch`). With the variable unset the build equals the frozen base byte for byte: 15534 `.vpr` and `.map` files, 10400 self-test files, `rejections.txt`, 5880 rejection texts.
Each setting: `regen_vpr.py` (tests/, doc examples, and tests/long), `cerastes-vir-selftest` (5200 lowering, 1597 rejection cases, "0 problems" in every setting), `rejections.py`, the rejection texts, and the 114 `rejected` tests outside `rejections.py`'s four directories (`rej_others.py`). Runs: `$S/il-analyst/run/<setting>/`.

## The list
| Setting | Changes |
|---|---|
| 824 | none |
| 824r | none |
| 828v | `static_local_ext_live_no_output.c` |
| all | the same |
| 828n | the same (the value use is a `return`, not an argument) |

**`tests/memory/static_local_ext_live_no_output.c`**
- Today: `// expect: verified`, `// expect: native-ok`, `// mode: c23, c++20`.
- Refusing: local `s` of `where`; the leak is `return &s;` under no atom (L14); the method is `get` (declared only); the site is the output atom `cerastes_owns(*r)` on its result (L9).
- Written to show: "`where` returns the address of `s` under no atom, so `s` is not handed out". That is the trust answer 828 (a) removes, so it cannot still show it. A file-scope variable does not show it either (no implicit atom). Either it becomes the pinned refusal of 828, or it is rewritten to stay `verified` without the leak (`static_local_ext_formal_no_output.c` already pins the comparison form).
- Twins that lose their target:
  - `tests/memory/negative/static_local_ext_live_hand_out.c` (`error check @ L23`): its point, that the `live` atom is what hands `s` out, loses its contrast.
  - `tests/memory/negative/static_local_ext_other_type_live.c` (`rejected @ L15`): independent of 828, needs only another positive twin.

**Value uses that stay accepted** (no method carrying the atom has an output atom or a result block): `negative/static_local_ext_address_arg{,_array,_element,_member,_member_element,_reads}.c`, `fnptr_ext_static_address_arg.c` and its `_checked` twin. None changes.

## Cross-check on edg-backend's probes [R] (`$S/il-analyst/eb/`)
- **S3:** of 81 rows accepted today, 828v leaves 6: five in-place controls and `vlibc_strcpy_d` (nothing in that unit calls `get`, so there is no site to refuse). Every "V" row is refused, `owning_static_addr_leaks` included.
- **S2:** 824r refuses every hole row (p01, p02, p03, p42, p48, p44, p16, p19b). **824 differs from 824r** by also refusing the tied or read-held borrows, which nothing comes back through (p11 to p12c, p15, p20 to p21b, p32, p44b, p57, p60 to p62); the corpus has none of them beside a handed-out local.
- **828n:** it accepts three more (`ctl_arg_to_body_fn`, `ctl_array_arg_to_body_fn`, `vlibc_strcpy_a`: `fill(buf)`, `bump(&counter)`, a `strcpy` whose result is unused) and no V row. `ctl_local_pointer_in_place` (`int *p = buf;`) stays refused. It took a least fixpoint over parameters, about 80 lines; the corpus gains nothing from it.

## Other facts
- A predicate instance cannot hand a block past the rule: it is refused in a contract without a body and in a function type's contract (`probes/p_inst.c`, `p_fnty.c`, both `unsupported_annotation` today). [R]
- A return-only reading of 828 is not enough: `int *p = &s; return p;` and `gp = &s;` leak with no `return &s` (`probes/p_flow.c`, `p_glob.c`, refused only by 828v). [R] The owner's (a) says "Such a return"; if the value-use rule is built, tell him it is wider than that wording. In the corpus both readings reach the same one test [I for the return-only one].
- **Where an address-only local would need a cover if it were not refused:** at a call of the bodiless method and in its callers, `cov_of` (`src/vir/lower.cpp:12838-12852`, which asks `static_handed_out`). Refusing keeps `cov_of` and every accepted program's Viper unchanged. [R for the code, I for the need]

## Final code, as I would write it
- **`src/vir/vir.cpp`:**
  - `static_address_leaves(program, local)`: the first function (and line) where the address of the local, a part or an element is used as a value. **In place, listed positively:** a `Deref`'s operand, a `Store`'s address, a `StoreE`'s target, the `ArrayZero`/`ArrayCopy` addresses, an `Atom`'s operand, the operands of a pointer comparison, each through `MemberAddr`/`ElemAddr`/`ReportAt`. Everything else is a value. Annotations (contracts, loop clauses, `check`, ghost statements) are skipped: nothing flows from them. Another global's initial `&s` counts (unreachable today: 0041 item 2 refuses it; keep it fail closed).
  - `static_refused_on`: two more refusals, `ResultBlock` (an `ensures` block site whose `atom_place` root is not a parameter's or a global's key) and, for a local that only leaves by address, `AddressOnly` (any atom of `output_sites`, or a `ResultBlock`).
- **Callers:** `refuse_handed_out_static` (encoder) and `bodiless_statics` (`check.cpp`) use `static_handed_out || static_address_leaves`. **`lower.cpp` keeps `static_handed_out` alone.**
- **Messages** (at the local's declaration, as today; today's "whose address `f` may hand out (one of its outputs may be the local ...)" is false for the new case):
  - "the `static` local `s`, whose address leaves this file in `where` (line N) without a permission, and the `ensures` of `get` gives `owns` of type `int`: a function defined elsewhere that kept the address can return it there (declare it at file scope ...)".
  - "... and the `ensures` of `make` gives a heap block on its result: a function defined elsewhere can return the local's address there, and the block would be the local (...)".
- **Tests:** the self-test has no case for either refusal; add one rejection case for each, beside the C tests.
- **Page:** `verifying.adoc:1720-1725` (the trusted address and the block gap) goes; `memory.adoc` near 1770 states the rule.

## Decisions for you
1. The owner's list is one `expect:` change plus two `twin:` lines. My default: flip the test to the pinned refusal, and re-point both twins to another verified `static_local_ext_*` test.
2. 828n: nothing in the corpus asks for it. It is the difference between refusing and accepting `bump(&counter)` or `fill(buf)` on a handed-out-nowhere local beside a bodiless function with an output, which is an ordinary program; I would offer it to him with that sentence.

No process of mine is left running. `$W`'s tracked files are untouched. `$S/s2-dev` can be removed.

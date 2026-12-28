**Questions: 3 answered. 2 points sent back: a candidate hole outside H2's scope (S1), and landing with a known gap, which is the owner's (question 3).**

R = read in the sources; I = inferred. I ran nothing. `types.c` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/third_party/edg/src/types.c`; `encode.cpp` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/h2-wt/src/backend/encode.cpp`.

## What must change in the rules (relay to edg-backend-6 now)

1. **(D) must also compare the type that the encoder uses** (blocking).
   - The encoder reads `r->type` and `v->type`, the composite, not the declarations.
   - So judge two things against the header's written type: each declaration of the primary file, and the composite itself.
   - The second check does not depend on the declaration list being complete, nor on anyone knowing every C rule. It is the backstop that the four rounds lacked.
2. **A written type that is null must not be skipped** (blocking).
   - `completed_signature` does `continue` on a null type (13743 ff.), which fails open.
   - For variables, `declared_type` is null whenever there is no defining declaration (`internal/il-inventory.md:6311`, `:6343`). An `extern` in the header followed by an `extern` in the `.c` file can hit this.
   - With an unknown type, compare the composite. If the header's own type is unknown, refuse.
3. **"The header's declaration" means every user-header declaration, if there are several.**
   - `composite_type` returns its first argument for an integer against an enumeration (types.c:15655, the `tk_integer` case), so the result depends on order.
   - Agreeing with only one of two header declarations is not enough. This fails closed; `ar_2ndhdr` is refused today already.
4. **Do not call `f_identical_types` on the whole function type** (it would refuse ordinary C).
   - In C23, `param_type.type` keeps the top-level qualifier (`il-inventory.md:5320`; il_def.h says "In C++ ... removed"). So `int f(const int x) {...}` against `int f(int x);` would differ.
   - Walk the result and the parameters one by one with `ITF_IGNORE_TOP_LEVEL_QUALIFIERS`, on `p->type` (adjusted), never on `p->declared_type` (it keeps the array form).
   - Do the same inside nested function types (`void (*cb)(const int)`).
   - Do not reuse `same_unqualified` (12935): it drops qualifiers at every pointer level.
5. **What `f_identical_types` does and does not see** [R, types.c:8021-8575].
   - It separates: an enumeration from its integer type, two enumerations, array bounds, and any VLA (never identical, even to itself: fails closed). It also separates pointee qualifiers, `_BitInt` width, calling convention, and a routine type's alignment.
   - It ignores: `noreturn`, unless `ITF_EXACT_DOES_NOT_RETURN_MATCH_REQUIRED` is set. Your noreturn rule covers the function itself, and a pointer to a noreturn function is refused (`fn_routine_signature`, `x->does_not_return`).
   - It also ignores cerastes attributes and the contract that a typedef carries. So "typedefs seen through" needs the words "except a contract type", which `fn_signature_type` and `variable_fn_type` compare (`annotation_mismatch`, 33448-33610).
6. **(T): a scoped C++ enumeration has a fixed type without writing one.**
   - `enum class e;` in the header and its definition in the `.cpp` are correct. A test on `has_explicit_enum_base` alone would probably refuse it [I].
   - Add it as a must-verify test, beside `enum e : int;`.
7. **C++ and (D).** Another parameter type is another function, or an error for `extern "C"`, so (D) can only add false refusals there.
   - Deduced results (`auto f();`) need `ITF_CHECK_DEDUCED_PLACEHOLDER_MATCH`, and exception specifications need `ITF_IGNORE_TOP_LEVEL_NOEXCEPT` (#536 judges those).
   - The simplest form is (D) for functions in C only, with the array rule for variables in both languages. Say so in the record.

## 1. Is the class closed?

**Soundness: fails closed. Settled:** with changes 1 to 3, (T), (D), the by-value enumeration, the atoms' rule, the `noreturn` rule and item 8 close every route that I can find. This is by reading, not a proof; the re-read decides.

| What a later declaration can do | Status |
|---|---|
| Complete a structure, union, enumeration or array object | (T) and the array rule |
| 6.2.7: enumeration for integer, array bound at any level, nested function types | (D) |
| C23: define a complete tag again | The header's type stays the one used. Members are compared (#3599), but a differing cerastes mark on a member is not (`attribute.h`, "Not checked"). The header's mark wins, so there is one meaning [I]. Add one test: `owning` only in the `.c` file |
| Repeat a typedef | Harmless: the header's text is already bound |
| Qualifiers: pointee, top level, `restrict` | #147; harmless; refused (0064 item 19) |
| `[static N]` added without a body | No second meaning, but calls are not checked. It is your owed N3; record there that a header's own bodiless `[static 5]` needs the same check |
| Attributes: `pure`, `decreases`, `malloc`, `weak`, `alias`, `ifunc`, `ms_abi`, `nonnull`, `unsequenced`, parameter marks | Refused (Re-read H2-R, 48 forms; I did not rerun them). `nodiscard` and `deprecated` are harmless |
| `inline`, `static`, `constexpr`, asm label | Refused or an error; C++ `inline` is harmless |
| `register`, storage class, `thread_local` | Harmless or an error |
| `alignas` on the `.c` file's definition of a header's variable | Not established (edg-backend-4 says so too). I expect harmless, since size and type do not change. One probe through the hook |
| Tentative definition or initializer; value of a constant; body of a specification function | Unknown value at `main`, `extern` is M8; item 8 |
| C++ default argument added later | Harmless: header text is bound before it |
| C++ `noexcept`, contracts on a redeclaration, linkage | #536; #3607; an error |
| C++ templates, specializations, lookup at instantiation | Refused today; M5 owes it (already on your list) |

Item 29's trusted list stays as it is, with D1.

**S1. Sent back to the orchestrator: a possible hole in a single file, older than S18, outside (D)'s words.**
- (D) covers user headers only. `check_reserved_library` (41337 ff.) refuses a contract, a mark, a body or `noreturn` on a C library function. It does not refuse another *type*.
- So `enum neg { A = -1, B = 0 }; enum neg rand(void);` below `<stdlib.h>` may make the result an enumeration, whose range is assumed for a trusted function (0018 items 4 and 12).
- Not determined: another gate may refuse it. **The run:** that file with a false `CERASTES_CHECK` on the result, first through the no-prover hook, then once in Silicon.
- If it verifies it is unsound and goes to the owner at once. The fail-closed fix is the same comparison against a protected file's declaration.

## 2. What (D) would refuse

**Soundness: fails closed. Settled:** with change 4, only two ordinary shapes are refused.

| Program | Outcome |
|---|---|
| `int f(int a[])` and `int *a`; `int m[2][3]` and `int (*m)[3]` | accepted, if `p->type` is compared |
| `const int x` in the definition only | accepted **only** with change 4 |
| typedef on one side; `size_t` and `unsigned long`; `bool` and `_Bool` | accepted (same integer kind) |
| `f()` and `f(void)` in C23 | accepted [I: both prototyped]; add a test |
| `char *` and `const char *`; `long` and `long long` | an error of the front end before (D) |
| contract on one side only; other or missing parameter names | accepted: not part of the type |
| `extern int t[];` and `int t[5]`; `int t[5]` and `int t[] = {...}` | (D) is silent; the array rule judges |
| **`unsigned` in the header, `enum mode` in the definition** | refused, intended; old C APIs do this |
| **`int (*p)[]` in the header, `int (*p)[5]` in the definition**, and the reverse | refused, the first intended; the reverse is harmless but rare |
| vlibc, `<stdlib.h>` | untouched while (D) asks for a user header. If S1 extends it, `noexcept` and `restrict` must stay ignored |

- Add must-verify tests for rows 1, 2, 3, 4 and 7. Name both refused shapes in item 30 and on the page.
- A scan of the headers under `tests/` and the doc examples (without `own_text_*`) found no `enum` and no row type in a prototype. So I expect no flip; the implementer's sweep decides.

## 3. Land in parts, or hold?

**Soundness: landing now would knowingly accept wrong programs. Advice: hold, as you propose.**
- The plan's acceptance for Commit 2 is "no two-file pair left that verifies with two answers inside the rule's claim". Its three-round rule allows pinning only for a finding that *fails closed*, and B1 and B2 do not. So neither you nor I can settle a landing with a listed gap; that is the owner's word.
- **Held, for a user:** nothing gets worse. Commit 1 is a split point and its page states a gap.
- **In parts, for a user:** more wrong programs are refused sooner, but the section would have to say "a known gap: a wrong program can be reported as verified" for enumerations and second declarations. That undoes its claim.
- **Set a limit now.** If the next re-read finds another *instance* of (T) or (D), fix it. If it finds a new *mechanism*, stop, and ask the owner whether to land with a narrower claim.
- **Should fix, whichever way:** the committed page's gap sentence (`verifying.adoc:1832` at HEAD) names only a structure. If the session ends before H2 lands, it must also name an enumeration, an array length and a second declaration with another type.

## Also to change in the texts
- Page draft and question 1734: add the enumeration, and "a second declaration must have the header's type".
- Record item 27: "every user-header declaration", "and the type the front end forms of them", "a contract type is not seen through", and what an unknown type does. This is your edit; it narrows nothing in 1718.

## Checked
- Read: the brief; briefing 7; audit reports 2, 5, 6 and 7; edg-backend-4 report 1 and edg-backend-5 report 2; the state log; record 0076 items 27 to 30; plan sections 3 to 6; `CompletedByThisFile`, `fn_signature_type`, `variable_fn_type`, `check_reserved_library`; EDG's identity, compatibility and composite code.
- Taken unverified: the auditors' runs, among them the 48 second-declaration forms and the linked pairs.

## Needs
- S1's probe (hook, then one Silicon run).
- The `alignas` probe and the `enum class e;` probe (hook).

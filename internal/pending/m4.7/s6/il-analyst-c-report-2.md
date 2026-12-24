# il-analyst-c report 2: question 825. STOPPED after the table; no code, no `part-s825.patch`

## Outcome
The front end's `address_taken` (il_def.h:11389, "TRUE if the address of this variable has been taken somewhere") is CLEAR in forms where a pointer or a reference to the static local exists at run time. It cannot be the only source of "nobody takes the address". cerastes refuses every one of those forms today, so no accepted program reaches one [R for the forms below]. $S/s3-dev still holds point 1's diff only.

Probes and dumps: `il-analyst-c/at/` (`scripts/cerastes-fe.sh --c23|--c++20 --il_display`, read by `il-analyst-c/atk.py`; outputs `*.at`). `-` = no `address_taken` line = FALSE.

## The gaps [R]
| Form | Probe | Front end | cerastes today |
|---|---|---|---|
| `return &_Generic(0, int: s, default: s);` | c2.c:4 | `s_generic ... address_taken=-` | `unsupported_expression` "taking the address of anything but a local variable or a member of a struct" (g1.c) |
| the same `+ 0`, or through `__extension__` | h10.c, h6.c | `-` | the same refusal |
| `return &__builtin_choose_expr(1, s, s);` (C) | c2.c:9 | `s_choose ... -` | the same refusal (g2.c) |
| reference template argument `t<s>()`; inside `use(&R)`, `take(R)`, `return &R`, `R = 1`, class template `H<s>` | p2.cpp:9-13, p1.cpp `targ_ref` | `-` (all five) | "a template is not supported" (v1.cpp) |
| asm memory operand `"=m"(s)`, `"m"(s)` | c3.c:1-2 | `-` | "an asm statement is not supported" (v2.c) |

- IL of c2.c:4: `eok_address_of` over `enk_c11_generic` whose result is `enk_variable s_generic` with `is_lvalue: TRUE`. The same `&_Generic` as an initializer, assignment, argument or conditional operand DOES set the flag (h1-h4, h9, `s_generic_init` c2.c:14).
- I did not check any of these on upstream EDG main, and filed no EDG bug.

## A second point: annotations do not set the flag [R]
`CERASTES_CHECK(&s != NULL)` (v6.c:3) and `[[cerastes::invariant(&s_i != NULL && ...)]]` (h7.c:9): flag `-`, and cerastes ACCEPTS both (the hook's rc 3); v6.vpr has `assert loc(GB_f__s_annot__0(), 0) != null`. No run-time pointer, but the planned `check_program` rule ("refuses a program in which the address is used as a value while the flag is clear") would turn these accepted programs into internal errors. An automatic local in the same place is refused already ("the address of `x` in an annotation, where the code never takes it", a1.c).

## The rest of the table [R]
- Flag SET (`address_taken: TRUE`):
  - C (c1.c): `&s`; `*&s`; `&*&s`; `&p` of a pointer local; through a macro; another static's initializer; `&s == NULL`, `&s == &s`, `&s - &s`, `if (&s)`, `!&s`; `?:`; `if (0)`; `0 &&`; compound literal; `__builtin_memcpy/memset/object_size/constant_p(&s)`; casts to `char *` and `long`; argument; comma; designated initializer; `({ &s; })`; initializer list; `switch`.
  - C++ (p1.cpp, p2.cpp): reference binding (lvalue, const, rvalue, `auto &&`, braced, `decltype(auto)`, `if` init); reference and const-reference result; argument to a reference parameter; `__builtin_addressof`; `__builtin_launder`; lambda body, `[&r = s]`, `[p = &s]`, nested and generic lambdas; local class member function, reference member, constructor, member initializer; `t<&s>`; template function instances (the prototype's variable is clear, the instance's set); `constexpr`, `constinit` and `static` reference or pointer; `static_assert(&s != nullptr)`; `(int &)s`, `static_cast<int &>`, `reinterpret_cast` bound or addressed; `?:` (also with `throw`), comma, `=`, `+=`, `++` lvalues bound or addressed; `operator++(E &)`; `new int *(&s)`; `W w{&s}`; `R x(s)`; `const_cast`; `&((s))`, `__extension__`.
- Flag CLEAR with no pointer: plain reads and writes, `++`, `+=`; `&*p` of a pointer local; `sizeof`, `typeof`, `decltype`, `noexcept`, `requires` operands; a variable-array bound; a value from `({ s; })`; lambda `[v = s]` and `[&] { s = 1; }`; `reinterpret_cast<char &>(s) = 0`; asm `"+r"(s)`.
- Default arguments naming a static local: the front end refuses them.
- By name, without a pointer: asm label, `section`, `used` on a `static` local are refused by cerastes (v3, v4, v5, v7).

## What I would do (not built)
Do not let the front end's mark decide alone. Clear the flag only where BOTH hold:
1. EDG's `address_taken` is FALSE; and
2. no expression of the VIR program (every body, contract, invariant, measure, ghost statement, and every global's initial value) uses the global's address otherwise than as the direct place of a load, of a store, or of its own implicit atom. One helper in vir.h, read by the encoder and recomputed by `check_program`, as `static_handed_out` is.

Why (2) closes the gaps [I]: VIR is what is verified, so a pointer that an accepted program can give away is a value in VIR; an accepted construct that made one VIR does not hold would be unsound whatever this rule says. The four forms stay harmless when a later milestone accepts templates or `_Generic`. It keeps the annotation-only case "taken" (refused as today, no internal error). (1) stays as a second condition for an expression the encoder drops. Not checked: that no encoder path drops an address today.
- Other choices: a positive walk of the IL in the encoder (every reference to the variable is a read or a direct store target; more code, and annotations are read apart); or leave 825 as M8 (the over-refusal stays, with its untrue message "whose address `pick` hands out").
- Same dependence elsewhere, no action proposed: the encoder makes an AUTOMATIC local a cell by this flag. Today the refusals above protect it (no reference template argument or asm is accepted, and `&_Generic` is refused). Whoever accepts `_Generic` under `&` must not rely on the flag.

## Note after the report: 823's message (the coordinator's decision: 825 is not built, it goes to M8)
- `refuse_handed_out_static` now says "whose address `pick` may hand out (one of its outputs may be the local or a part of it)" for every refusal of a handed-out local ((A), (B), (C)). "of the local's type" would be untrue where the cover is `live` or a scalar leaf. `check.cpp`'s messages name no function and are unchanged.
- [R] Rebuilt; audit and source probes: same categories, lines and items; self-test 5177 / 1587, 0 problems; `rejections.py` record identical to s2's (5830 runs). The regeneration was not repeated (a message only).
- Final `part-s823.patch` (against c821, sha256 5f9a78ca...). In $W all of it applies by dry run except `internal/encoding.md`, for which `il-analyst-c/part-s823-encoding-U0.patch` (unchanged, applies).

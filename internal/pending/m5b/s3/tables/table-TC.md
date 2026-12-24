# Table T-C (M5b session 3, Part C), base = 707518db46, stock build c/base-bin; IL by cerastes-fe (c/tc/ilsum.py)
Probes: c/tc/p*.c[pp] (h.h: GH(...) = the spec-only attribute). "ghost" = a spec-only declaration, `b` its name.

## (a) C modes and an undeclared call (`int g(void){return b(1);} GH(void b(int x){});`)
| mode | the call | the lemma after it | exit |
|---|---|---|---|
| `--clang_version=210108 --c23` (**cerastes**), same with `--c17` | warning "declared implicitly" | warning "incompatible with previous" | 0 (hole) |
| `--gcc --c23`, `--clang --c23`, gnu 30300/140000 | warning | warning | 0 (hole) |
| `--gcc`/`--clang` `--gnu_version=140000 --c89` | remark | warning | 0 (hole) |
| `--c23` plain, `--microsoft --c23` | warning | error "incompatible" | 2 |
| `--c23 --strict` (and `--c99/11 --strict`) | error "undefined" | | 2 |
| `--c89/--c99/--c11/--c17` plain, `--old_c`, `--microsoft --c99` | warning (old_c, c89 alike) | `[[...]]` not parsed: error | 2 |
| `--svr4` with `--c23` | command-line error | | |
| C++ (any) | error (not a C++ feature) | | 2 |
Native gcc 15/clang 21 refuse the erased program in C17 and C23 ([R] c/tc/nat.c).

## (b) Routes to a real entity of the name (today's result in cerastes's mode; "2" = two routines `b`, rc 0)
| probe | route | today | with the check |
|---|---|---|---|
| p01 (u01), s01 | call in a function body; call in an earlier lemma (p07a) | 2: the real call names the implicit one | error |
| p02, p03c | sizeof, typeof, __typeof__, _Alignof(typeof), __builtin_constant_p | 2 | error |
| p03a, p03b, p03e | if (0), ?:/&& not evaluated, _Generic arm, __builtin_choose_expr | 2 | error |
| p04 | two implicit calls | 2 | error |
| p05, p05b-e | type mismatch: `int b(char*)`, `int b(int)`, variadic: compatible-error already; `void b`, `int b(char)`: 2 | 2 or existing error | error |
| p06a-c | made by a contract / check argument | 2 (the implicit routine stays real in the IL) | error |
| p07a, c, d, e | made by spec-only code (lemma body, ghost statement, ghost initializer) | 2 (real routine) | error |
| p09g | implicit call after a ghost local's block closed | 2 | error |
| p17a, p17b, p17f, p17g | the lemma static / inline / extern / with a contract | 2 | error |
| p17d | `GH(void b(int a[sizeof(b(1))]){})`: implicit in its own parameter list | 2 | error |
| p03d | implicit at file scope (sizeof in a file-scope bound) | error "declared before" already | same |
| p08a-g, p17e | block-scope `extern`/plain declaration before (closed scope) | existing error ("incompatible" / "declared before" / linkage) | same |
| p09n, v1-v3 | **the same, `--gcc --gnu_version=30300` (gcc < 3.4)**: function or variable, incompatible | only a warning: 2 entities, rc 0 | error |
| p13a, p13b, p17c | ghost variable after an implicit function | existing error "incompatible" | same |
| p10a, p10h | builtin name (abs, strlen) after an implicit call | 2 | error |
| p10b-d, f, g | `__builtin_X` in real code, lemma `X` | separate entities, no diagnostic, correct | same (accepted) |
| p10e, n1g, n1l | a lemma named `__builtin_abs` etc. | existing error "declared before" | same |
| p10i | printf after implicit call | existing error | same |
| p11a | old-style lemma definition | error (C23) | same |
| p15 | `(b)(1)`: no implicit declaration | error "undefined" | same |
| p16 | label / tag named b | accepted (other name spaces) | same |
| p12a-d | asm label "b", alias("b"), #pragma weak (strings only) | accepted; no second routine | listed, not changed |

## (b') Mirror: a real declaration AFTER the spec-only one
p09a-e, k-m, p13c, p09h: existing errors ("declared again" / "incompatible"), also gnu 30300 (file-scope lemma is
never "discarded"). An implicit declaration after it is impossible: the lemma is visible at file scope, or a local
object hides it and the call names the object. p09i/j (a block `extern` inside spec-only code) make no spec-only
entity.

## (b'') C++20 (no implicit declarations)
p14a, b, d, m, n, o, h: block declaration / hidden friend before the lemma: existing error "declared before".
p14j, l: after: existing errors. p14c (`void b(int)` block, lemma `b(long)`): a different overload: Part O's matter.
p14f, g, q (extern "C" in a namespace beside a lemma): two routines, each call names the one the erased program
names. Note: spec-only code inside `extern "C" { ...; }` is declared with C++ linkage (the injection runs outside).

## (c) One check
The external symbol of the name. `create_external_symbol_for_linked_entity` (decls.c, after
`f_find_external_symbol`) sees every declaration with linkage in the TU, in any scope, discarded or not, implicit or
not, function or variable. Record there, in C mode, one front-end bit in `a_decl_parse_state` (no IL change);
`attach_spec_only_attribute` errors on `ok && !diagnosed && bit`. (`declares_new_routine`, which Part Q uses, is
not enough: gcc < 3.4 clears the external symbol's routine first, and it says nothing of variables.)
Message: the existing `ec_spec_only_redeclares` ("... was declared before: spec-only code cannot redeclare it") at
the attribute; the front end's warning at the declarator already names the implicit declaration.
Wider than the rule's words (any pre-existing external name, not only an implicit one): refuses more, only in the
gcc < 3.4 modes beyond the implicit case.

## (d) The second nets
n1 (position net): no program found (n1a-n1l, p14*): explicit specializations are refused as templates; every
redeclaration found sets `dps->prev_type` first (members, namespace members, friends, builtins, gnu_inline).
decls.c:5215 sets prev_type whenever an existing IL entry is reused. A written reason, plus an instrumented run of
all GH tests in step 2 to show nothing reaches it.
n2 (spec-only operator new/delete): unreachable: the mark is attached only by attach_spec_only_attribute (which
refuses every sfk_operator / sfk_udl_operator routine) and by the block route (variables only); the mark cannot be
written by hand (`[[edg::r_ghost]]` / `r_ghost()` without code is a parse error, n2a-c). Reason into the comment.

## Outside Part C (found while probing)
sb1/sb5: a **structured binding** in spec-only code at file or namespace scope is accepted and its names are NOT
spec-only: `int c = 1; int arr[2]; namespace N { GH(auto [c, d] = arr); int g() { return c; } }` compiles with rc 0,
no diagnostic, and `g` returns the ghost `c`; the erased program returns `::c`. cerastes refuses it by its own rules
(no ghost global; its reference net), so verify is not fooled. At block scope the front end refuses it (sb2, sb3).

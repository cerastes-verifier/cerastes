# T-R (edg-fork-r, base c7c4769bca; written 2026-12-23 03:35Z)

Probes: $S/r/probes/ (gen.py, gen2.py generate them; run.sh = rc and error lines; ildcheck.sh = error
types/nodes in the IL of an accepted program; results base.txt, base-il.txt, base2.txt).
Common header: `Q` = edg::r_pre, `E` = edg::r_post, `g(F)` a constexpr function template returning true.
Shape `ft` = `template<class T> int f(T x, int n) Q(g(LAMBDA)); f(1, 2);` ("-sizeof": `sizeof(LAMBDA) > 0`);
`mt` = member template of a non-template class, `mtct` = member template of a class template, `mct` =
non-template member of a class template; result-name rows use `E(r, ...)`.

## 1. Cases 10, 11, 14 [R]
| case | extra line today | why it was quiet before e88c89dc43 (probe: f0ed5525af + merge 9a911cb420) |
|---|---|---|
| 10 `[]{ return sizeof(x) > 0; }()` | `bad attribute argument substitution` after `identifier "x" is undefined` | the template's expression was a resolved member call with result `bool`; the rescan of the lambda printed the body error (it always did), but the call kept type `bool`, so no error node (attribute.c `expr_contains_error` FALSE). Today the template's call is dependent (`call, result type <unknown>`), the call is redone on the new lambda, whose return type is the error type: error node: second error |
| 11 `E(r, [&]{ return r > 0; }())` | `identifier "r" is undefined` before the substitution error | the template's expression had result `<error type>` (the lambda's deduced type, after "a parameter is not allowed"), so the substitution failed before the lambda was ever rescanned (gdb: copy_template_param_lambda_expr not reached). Today the type is dependent, so the lambda is rescanned and its body error is printed (body diagnostics are not, and were not, suppressed: a new function scope clears the expression stack) |
| 14 (11 in a member template of a class template) | same | same |

So no suppression was removed by e88c89dc43: the lambda is now treated as dependent at the declaration.

Upstream outside an attribute: an error in a lambda's body is outside the immediate context and is printed
(case 20's static_assert; the probes below) [R for the fork's rescans; unmodified upstream not built].

## 2. Where a rescanned lambda's failure can be seen [R]
(1) visible errors (body errors): the diagnostic counters (`a_diag_count_snapshot`, error.h);
(2) suppressed errors of the header/captures evaluated in the rescan's own expression stack entry:
`expr_stack_entry.any_suppressed_error` (il.c copy_template_param_lambda_expr);
(3) a `decltype` anywhere in the lambda (parameter, return type, noexcept, body): scan_decltype_operator
(expr.c 18470) suppresses it because `scope_stack_top().is_rescan`, in an expression stack of its own, so it
reaches neither (1) nor (2); it only sets the scope's `error_detected`, which dies with the scope. This is the
source of every silent shape found.

## 3. Shapes today (function template, member template, member template of a class template alike) [R]
"silent" = rc 0, no diagnostic, error types in the instance's IL.

| shape (probe) | today | R2 must print |
|---|---|---|
| parameter `decltype(x)` / `decltype(n)` / `decltype(x+1)`, used or unused, lambda not called (ft-par_{dep,dep_u,pl,pl_u,expr}-sizeof, res_par) | silent | bad substitution |
| the same, lambda passed to `g` (…-call) | internal error lower_name.c:10235 | bad substitution |
| `int (*)(decltype(x))` parameter (nested_sig) | silent / same internal error | bad substitution |
| return type `-> decltype(x)`/`(n)`/`(r)` (ret_dep, ret_pl, res_ret) | silent | bad substitution |
| `noexcept(sizeof(decltype(x)) > 0)` (x-sig_x_noexdt) | silent | bad substitution |
| body `decltype(x) a{};`, `static_cast<decltype(x)>(0)`, `decltype(x) m` in a local class, `for`, `if constexpr`, `new`, `noexcept(...)`, template argument, `alignas(decltype(x))` (x-x_*, body_dt) | silent | one error |
| body returns `decltype(x){}`, with `auto` or `decltype(auto)` (x-sig_x_autodt, x_dtauto) | silent | one error |
| body `int c[sizeof(decltype(x))]`, `enum E : decltype(x)`, `static_assert(sizeof(decltype(x)))`, `auto b = decltype(x){}` (x_arr, x_enum, x_sizeofdt, x_auto) | internal errors (declarator.c:171, decl_spec.c:5437, decls.c:15723, decls.c:22636) | one error |
| parameter `int (&)[sizeof(x)]`, return `int(*)[sizeof(x)]` (par_sz, ret_tmpl) | internal error "missing default rescan info" (exprutil.c:4886) | one error |
| body `return n > 0;` / `n;` / `return x;` (body_plain, body_void, ret_auto) | `a parameter is not allowed` (declaration) + `identifier "n" is undefined` (instance), no substitution error | `a parameter is not allowed` + bad substitution (as cases 11, 14) |
| body `sizeof(x)`, `alignas(sizeof(x))`, result name (attr_al, res_body) | the body error alone | unchanged (as case 10's recording) |
| init-capture `[z = x]`, `[z = n]`, `[z = decltype(x){}]`, `[z = sizeof(x)]`, `[z = r]` | bad substitution | unchanged |
| capture `[x]`, `[n]` | `parameter "x" is not a variable` + `identifier "x" is undefined` | declaration error + bad substitution |
| capture default `[&]` with no use | accepted (correct) | unchanged |
| default argument of a lambda parameter; `noexcept(noexcept(n))`, `noexcept(sizeof(x))`; `requires` on the lambda | the front end's own error(s) | at most one substitution-time error |
| template parameter list (`[]<decltype(x) N>`, `<class U = decltype(x)>`, requires) | bad substitution (generic lambdas are refused) | unchanged |
| `mct` (all of the above) | accepted, no error type in the IL: the names resolve | unchanged |
| supported: `h(T{})` with an SFINAE candidate whose decltype fails, `decltype(T{})` in body/parameter/return | accepted | unchanged |

## 4. Side finding (not R; not fixed) [R]
A requires-expression in a lambda that is rescanned for an instance is evaluated as satisfied when it is not:
`template<class T> auto f(T) -> decltype([]{ static_assert(!requires(T t){ t.nope(); }); return 1; }());`
with T = int fails the static_assert (clang 21 and g++ accept); the same in a default template argument and in
an attribute's lambda (probes z-*.cpp). Without static_assert it is silent: the contract's value differs from
the program's. Unmodified upstream was not built: [I] that it is upstream's (no attribute is involved in the
decltype probe). A requires-expression written directly in an attribute is right.

## 5. requires-expressions (added after report 1; checked at 37a500b974, i.e. before R2) [R]
Cause: a lambda that is copied for an instance is scanned from its tokens with the template parameters bound to
their names only (no instantiation scope with arguments). scan_requires_expr's "previously parsed" branch then
substitutes with `get_current_subst_pairs()`, which is empty, and requires_expr_satisfied_full skips every
requirement: the value is `true`.
| shape | before R2 | R2 |
|---|---|---|
| `static_assert(!requires(T t){ t.nope(); })` (z-lam_sa_member), the same with `requires { typename T::nope; }` (z-lam_sa_typename), in a member template (y-mt) | WRONG: the assertion fails (value taken true) | bad substitution |
| `return !requires { typename T::nope; };` (z-lam_typename) | WRONG and silent ([I] from the static_assert forms: the value is `false` where `true` is meant) | bad substitution |
| `static_assert(requires(T t){ t + 1; })` (z-lam_sa_true) | right by luck | bad substitution (refused) |
| concept-ids `C<T>`, satisfied or not (z-lam_sa_concept, c-c_*) | right | unchanged |
| requires-expression written in the attribute itself (z-attr_direct*), in a non-template member of a class template (z-mct) | right | unchanged |
| no attribute: lambda in a trailing return type or a default template argument (bug-requires/) | WRONG | unchanged (bug candidate for Part U) |

## 6. After Audit R (edg-fork-r-2, m5b-r 37694e3910) [R]
Method: each body as the lambda of `r_pre` in a template and in a non-template function (`r/fix/gen*.py`, `cmp.sh`,
`dump.py`: the normalized IL tree of the instance's argument, compared). About 135 bodies.
| family | before (e1d13e0be3) | now |
|---|---|---|
| lambda inside a requires-expression of the attribute | silent: error types, wrong value; or internal errors | error at the declaration |
| local class / union with default member initializer | silent: initializer lost (dik_zero) | substitution error (any class, union) |
| enumeration in the lambda | silent: enumerator and `auto` return type stay dependent | substitution error |
| default argument (lambda's own, nested lambda's, local function declaration's) | silent: not converted (double for int; int for class W, no constructor) | substitution error |
| nested lambda with `-> T` | loud: "identifier T is undefined" | unchanged (over-refusal) |
| nested `[](auto... a)` | loud: "cannot be called" | unchanged |
| `static` local | loud: "a lambda is not permitted in this context" at the template | unchanged |
| `new T[n]{..}` | the cleanup of a throwing initializer is absent from the copy (exception path only, no value) | unchanged |
| every other body tried (locals, using, bindings, nested and generic lambdas, control flow, init lists, conversions in initializers, assignments, arguments and returns, noexcept, static_assert) | the non-template's tree (differences: names of T, functions instantiated only in the non-template) | unchanged |

Not body families (older than R, not changed): with a dependent operand the instance's `(Xb)` argument is not
converted to bool (`Q(x)` with T = double or a class with `explicit operator bool`: the argument has type double,
or the class; no conversion in the IL) (`r/fix/bool1.cpp`, `bool3.cpp`).


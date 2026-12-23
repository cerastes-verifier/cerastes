# edg-fork-r-2, report 3: Audit R's findings fixed on m5b-r (2026-12-23 04:27Z)

**Outcome:** both blocking items are closed by refusals, three commits on top of `e1d13e0be3`; m5b-r head
`37694e3910`. A third body family turned up (default arguments not converted; enumerations stay dependent, counted with
classes), refused too. **One older hole outside R's words remains and needs your decision** (below). [R] = run here.

## Commits
| commit | what |
|---|---|
| `15bc3c9493` | item 1: a lambda inside a requires-expression in a registered attribute's argument of a templated declaration is an error where the declaration is scanned |
| `a33326287d` | item 2 and the new family: a class, union, enumeration or default argument declared in a rescanned attribute lambda is the substitution error |
| `37694e3910` | should-fix 6: cases 21 to 28 of `GH-postfunc-subst-error-lambda` (hold what works today) |

## Item 1: why at the declaration, and the flag around 2570 not set
The requires-expression's tokens are parsed once, at the template's declaration (`rrd` caches it); later scans skip
them and substitute the stored form. So a check in `scan_lambda_expression` at that parse catches every case, also
uninstantiated templates and lambdas with parameters (internal errors before). The flag around `attribute.c` 2570
was not added: after this rule no lambda written in the argument is copied outside the substitution window, and the
flag would make generic lambdas in callees' signatures new refusals there.

Routes [R unless marked]:
| route | protection |
|---|---|
| `scan_template_declaration` for an instance (`make_template_function`) | the template's declaration already errored |
| member (not a template) of a class template; member template; friend | dependent context at the declaration: error (cases 7, 8; friend not tried with requires [I]) |
| abbreviated function template, leading or trailing attribute | error (case 10, `r/fix/abbr*.cpp`) |
| explicit specialization | cannot carry the attribute unless the template does ("... the template does not have it"), so the template errored |
| default argument evaluated inside the argument (of a function declared elsewhere) | not the attribute's text; scanned at its function, as for any code [I] |
| concept-id -> `constraint_satisfied_full` and its cache | the concept's lambdas are not the attribute's text; accepted (`-requires-lambda-ok` case 4); ordinary upstream behaviour |
| substitution of the attribute (`copy_of_attributes_with_substitution`) | R2 (flag on) |

## Item 2 and the body survey
About 135 bodies, template against non-template, by the instance's IL (table-TR.md section 6). Wrong without a
diagnostic, all refused now: local classes/unions (lc10), enumerations, default arguments (the lambda's own, a
nested lambda's, a local function declaration's; `[](W a = 3)` passed an int with no constructor). That is three
families with the requires-expression, not more than three, so the rule was not turned round. Cause of all but the
first [I, consistent with the trees]: the copy is scanned in a pushed template declaration scope
(`copy_template_param_lambda_expr`), so what templates defer is never done. Other deferred things could exist that
no body of mine hit: **if you want closure rather than a list, the rule should turn round (accept only named forms
of a body), or Part U fixes the scope.** Loud over-refusals left as they were: nested `-> T`, `[](auto... a)`,
`static` local. New over-refusals by my rule: any class/enum/default argument in such a lambda, also harmless ones
(3 of the auditor's `fr*_OK` probes); a member of a class template that is not a template stays accepted (its
values are right).

## Open, older than R: needs a decision
With a dependent operand, the instance's `(Xb)` argument is **not converted to bool**: `Q(x)` with T = double gives
an argument of type double; with a class with `explicit operator bool` the argument is the class, no conversion call
in the IL (`r/fix/bool1.cpp`, `bool3.cpp`; same on `c7c4769bca`). No lambda is involved. So "no contract reaches an
instance with a value its text does not have" does not hold yet for a consumer that reads the value without
converting. I did not look at what cerastes's encoder does with such a type, and did not touch it (not assigned).
I would give it to session 2 (convert in `substitute_attribute_expr_full`) after checking cerastes fails closed.

## Proofs [R] (native clang-21 stock build)
- `GH-postfunc-requires-lambda`: `e1d13e0be3` 0 ok / 11 FAIL (10 rc 0, 1 internal error), now 11 ok; `-ok` 4/4 both.
- `GH-postfunc-subst-error-lambda-local`: 0 ok / 8 FAIL (all rc 0), now 8 ok; `-ok` 3/3 both.
- Cases 21 to 28: pass on `e1d13e0be3` too (hold what works). Whole file 28 ok; at `37a500b974` 2 ok / 26 FAIL.
- All attribute `GH-*` tests (884 runs), `e1d13e0be3` against head: cpfe differs only in the 19 new cases; cpfe-cp
  identical. `--compare` on the postfunc tests: only five IL-display recordings differ (placeholders the harness
  normalizes), the same five on `e1d13e0be3`. `GH-spec-only-empty-decl-c` cannot be run by the tool, as before.
- Probes (the lane's and the auditor's directories, 1119 files): 278 accepted, 3 of them with error types in the IL
  (`p6/e07n`, `p7/e07_T`, `e08_T`: a callee's signature, `decltype(u)` in a lambda in a trailing return type, no
  attribute lambda; audit note 14, unchanged). Internal errors 40 before, 13 now, all 13 also before.
- Should-fix 3: built `5a68cb29c4`: `p9/two2.cpp` prints the same one line there and at `37a500b974` (the second
  line needs R2). It does not tell them apart; no case added. Fold `37a500b974` into R1 when picking.
- Should-fix 5: `ext_intf.rst` says what the code does (a nested generic lambda's requires-expression is accepted).
- Trial cherry-pick of all six commits onto `81af5f444b`: no conflict, builds, the 884 runs equal head's. Worktree
  and builds removed.
- Item 2's reproducer without an attribute: `r/bug-local-class/` (clang 21 accepts, the fork rejects; gcc 16
  rejects the class definition inside `decltype` by its own rule).
- Not run: EDG's harness (box), 32-bit, any cerastes build. `--record` and `changes.log` `_cp` lines done.

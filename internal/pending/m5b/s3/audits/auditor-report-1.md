# Audit O and C, M5b session 3, tip 26e955d4da (parent base-bin = 707518db46 + the merge)

**Verdict: Part C, the structured binding, the front end's own text, folding.c: pass. Part O: NOT yet; two blocking holes (1, 2), both with small fixes.**
The template binding stands (no refusal needed in its place) once 1 is fixed. Both holes also exist on the parent; neither can be reached through
cerastes while record 0074 item 16 refuses a lemma in a namespace or with a shared name [I, from the record]: they block the session that lifts it.
All probes: /tmp/claude-1000/s/171675726538/scratchpad/audit-oc/q/ (rp.py: ghost and erased in CM, --g++, default; clang++-21 and g++ for the erased one).
"Silent" = a static_assert shows another value in the ghost program, no name error.

## Findings

1. **BLOCKING. A hidden friend counts as "a function of the program" in the set.** src/attribute.c `spec_only_function_in_symbol` (others = TRUE for any
   member) and src/expr.c `only_program_function` (~40665). [R: q/a01, a02, a09, a11, m02; all modes; also on the parent]
       struct Fn { template <class T> constexpr int operator()(T) const { return 2; } };  inline constexpr Fn h{};
       namespace N { struct K { friend constexpr int h(K) { return 1; } };  GHOST(void h(int q) { })
                     constexpr int g() { return h(K()); }  template <class T> constexpr int gt(T t) { return h(t); } }
   N::g() and N::gt(K()): 1 with the ghost, 2 erased (EDG, clang, g++). The symbol of h in N holds the ghost and the friend, which ordinary lookup does
   not see; the ghost stops the lookup at N, the outer h (object, function a01, class m02, template a11 with an explicit argument list) is hidden, and
   argument-dependent lookup supplies the friend, a real function. In a template (gt) the binding binds the invisible friend itself.
   **Fix:** a member that ordinary lookup does not see is not "others" (`is_invisible && !is_class_member` on the member itself, not on its fundamental
   symbol: overload.c:319 `symbol_is_invisible_friend`), so the set is all spec-only and is the name error; `only_program_function` returns NULL when `only` is
   such a member (its position before the name check matters: today it turns the set into sk_routine), but such a member must still count for `more`
   (the erased program has a set there too: q/c04 is the same in both today and must stay so).
   **Test:** a01, a02 (g and gt), a11, m02 as errors; -ok: friend and ghost with no use from inside N; c04.

2. **BLOCKING. A using-declaration that names a ghost alone is accepted, and the written reason ("the erased program does not compile") is false.**
   src/decls.c `nonmember_using_declaration`; ext_intf.rst "(a using-declaration alone)". [R: q/b01, b02, b03; all modes; also on the parent]
       namespace P { constexpr int h(int) { return 1; } }   namespace N { using namespace P;  GHOST(void h(Q q) { }) }
       namespace M { constexpr int h(double) { return 2; }  using N::h;  constexpr int g() { return h(1); } }
   Qualified lookup of N::h goes on to P when N has no h of its own: erased g() = 1, ghost g() = 2, silent. Also `using ::h` with a global ghost and a global
   using-directive (b02), and two block-scope using-declarations (b03).
   **Fix:** put 060146232f back. [R: the lane's binary with it refuses b01, b02, b03.] It needs 1's change too: with a hidden friend in N (q/n01) it still accepts,
   silently 2 for 1. Its tag exception is right (a tag of N itself stops the erased lookup) [I].
   **Test:** b01, b02, b03, n01; and the case-23 change of GH-spec-only-names that commit needs.

3. **Should fix (the same cause as 1; not reachable in cerastes's configuration).** Where template bodies are scanned late (stock EDG's default with --clang_version and
   --g++), {ghost, real function declared after the template} counts as mixed. q/g07 (default clang and g++ options): silent, N::g(K()) = 1 for 2; with
   --no_defer_parse_function_templates it is the name error. ALL_TEMPLATE_INFO_IN_IL turns the deferral off in cerastes (host_envir.h:787-801; record 0002).
   **Fix:** "others" also leaves out a member that is not visible by its decl_seq (the test of `candidate_function_is_visible`, overload.c:5128). Test: g07 without the option.

4. **Should fix, older than the commits: the "known and accepted" block-scope `extern` in spec-only code CAN change what real code means.** [R: q/i01 to i04]
       GHOST(void l(int q) { extern alignas(64) int v; })   extern int v;   // C23, standard syntax
   `__alignof__(v)` is 64 with the ghost code, 4 without; `weak` changes `__builtin_constant_p(&v != nullptr)` and a requires-expression. No error. What did not change:
   the type of an array without a bound, an unprototyped function (C17), the overload set; noexcept and a different return type are errors (c07, c08, h01, h02).
   Today record 0074 item 16 lets a lemma declare only locals with an initializer, which refuses it in cerastes [I: read, not run].
   **Fix:** refuse a block-scope `extern` declaration inside spec-only code (C and C++), or list the limit as "changes real code" and keep the refusal in cerastes.

5. **Should fix or list, older: a ghost function hides a class template from the lookup that decides `<` after a dependent member access.** q/g06: outer `template <int> struct h`,
   ghost h in N, `t.h < 3 > (0)` in a template of N. With the ghost it is two comparisons; clang's erased program reads a member template call, so
   `requires { t.h < 3 > (0); }` is true for false (and false for true), silent. EDG's own erased program is an error ("type name is not allowed"). Very contrived. This lookup is
   in the lexer, not in scan_identifier: H2 does not see it. (An outer function template, q/g10: no difference in EDG.)

6. **Note, older, outside O and C: spec-only code that instantiates a class template with a friend definition changes real code** (stateful templates). q/b07 (lemma body), k01 (the argument
   of a registered attribute: `r_pre(sizeof(Set<0>) > 0)`), k02 (overload resolution of a real call converts to the ghost's parameter type `Set<0>`):
   `requires`-style probes flip, silent. No name rule can see it. I found no text about it in the notes, record 0074 or the drafts: it should be a written limit with a cerastes-side
   answer. Whether cerastes at today's pin accepts k01's form: not determined (would settle it: one `cerastes verify` of k01 with `cerastes::requires`).

7. **Note, documentation** (ext_intf.rst): "When overload resolution selects a function of the program, it is the one that the program without the spec-only code selects" is false until 1 to 3 are in;
   "a using-declaration alone" goes with 2; the template paragraph's "is not an error there" is true for signatures, constraints and requires-expressions only: in a function BODY
   the instantiation scans the tokens again and a better ghost is the name error (gen/c5_body_u_CM.cpp). Stricter than promised, not unsound.

8. **Note, false refusals beyond the listed limits:** a using-directive that nominates both a namespace with a ghost and one with a real variable or class of the name: '"h" is ambiguous' (l01, l02, l03; error, right to stay).
   A lemma named like a customization point (`begin`, `size`) in the namespace of a type used with library concepts: the listed "nothing viable" limit reaches into library headers [I].

## Question 1031 (the early error for a selected ghost)
**The alternative is as strict; the uniform early error is not needed.** When errors are issued, a selected, not deleted spec-only function has one way on: select_and_prepare_to_call_overloaded_function
builds its operand (`make_resolved_overloaded_function_operand`), which goes through `function_lvalue_expr` / `function_rvalue_expr` (il.c), whose check is a hard error; anything that stops before that is another issued error,
and a call recorded in a template definition comes back through scan_identifier's `sk_routine` check. The other callers of select_overloaded_function select constructors, guides and operator new, which cannot be spec-only.
[R] The parent has exactly the node check: q/d01 and d02 (over 60 contexts: unevaluated operands, discarded and unreachable code, constants, bit-fields, default arguments, noexcept, lambdas, range-for, consteval, conversions,
instantiations) give the name error on every line where the tip gives it. Conditions: "none viable" and "ambiguous" stay early always; the deleted case and `!expr_error_should_be_issued()` stay early
(there an argument conversion can fail softly before the node); call `expr_error_should_be_issued()` only once a ghost is known to be selected, since it records a suppressed error. The gain is only the unchanged warning: re-recording case 7 is equally sound.

## The briefing's questions
- (1) No silent failed resolution found: SFINAE, requires, concepts, noexcept, if constexpr, deduction, CTAD guide, generic lambdas, late default arguments and member initializers; first asked in a lemma body, a ghost variable or a contract, then by real code
  (gen2.py: 2720 programs: 1680 the same, 1040 the name error, 0 differences). The error is `pos_sy_error`: only `globally_suppress_diagnostics` (lexer and preprocessor uses) drops it; the repeat filter keeps the first.
- (2) H2: no use missed except 5. (3) False through 1, 2 (and 3); true elsewhere probed. (4) 8 and the listed limits.
- **The binding:** gen.py, 68 positions (every one the briefing names) x 12 configurations, unqualified in CM and --g++, `::h` and `W::h` in CM: 3264 programs: 2658 the same, 606 the name error, 0 differences, 0 crashes. By hand: the same function
  found twice (c01, c02, t04), inline namespaces (c03), a using-declaration before later overloads (a03, a05, t02, t03), block-scope using (c06), the non-dependent call against later argument-dependent finds (c05). I am convinced, with 1's correction.
- (5) Part C: 18 C and 14 C++ forms (e*, f*): static, thread-local, typedef'd, shadowed, builtin, linkage-block forms: an error, or two entities that each keep their meaning (`__builtin_abs`, an asm label, C++ linkage beside `extern "C"`).
- (6) Both reasons hold by reading (attach_spec_only_attribute checks prev_type and refuses operators before the nets); I did not rerun the lane's instrumented count.
- (7) No attribute can lose its event: the flag is set in three places, each scans an inserted buffer closed by an end-of-source token and restores the old value; the event is recorded at parsing, after nested scans have restored it. By reading; events not printed.
- folding.c: right (a nonnegative operand that reads negative after the shift). Read only.

## Reproduced / not looked at
"Fails on its parent" [R]: implicit-decl-c 4 of 4, old-gcc 1 of 1, mixed-value 18 of 19, mixed-template-ok 3 of 4 with sft2.py's options, struct-binding 4 of 4, cleanup-set 3 of 3 fail on base, all pass on the tip; implicit-decl-ok-c passes on both.
No change of il_def.h; no `cerastes` in an added line; no attribution trailer; the binaries audited are byte-identical to tip1-bin and base-bin.
One crash, the same erased (so not the ghost code's): --microsoft on q/g08, "missing default rescan info" (exprutil.c:4955).
Not looked at: edgy and recordings, cpfe-cp, C `overloadable` sets, C++23/26 (expansion statements), modules, coroutines, --microsoft, a cerastes build.

# Re-read of Audit O and C's fixes: 26e955d4da..a07ced0d7c (branch m5b-o2), 2026-12-24

**Verdict: NOT yet: one blocking hole (1), small fix. Items 1, 2, 3 of the first audit are closed for its probes, c04 is unchanged; item 4 is closed only in part (2, 3).**
All holes below also exist on the parent (tip1-bin): the fixes opened none. Probes: q/ beside this file (`cmp.py`: ghost and erased in CM, --g++, --g++ late scan; clang++-21 and g++ for the erased one).
"Silent" = another value in the ghost program and no error. [R] = run or read here, [I] = inferred.

## Findings

1. **BLOCKING. A using-declaration makes a hidden friend visible, so {ghost, hidden friend} becomes "mixed" again in the scope that has the using-declaration.**
   src/decls.c, the loop over the set in `nonmember_using_declaration` (17555); `make_namespace_projection_symbol` does not carry `is_invisible`, and the helper tests the projection. [R: q/t01b, t01c, t19, t20, t21; all modes]
       namespace N { struct h { }; struct F { friend constexpr int h(long) { return 1; } };  GHOST(void h(Q q) { }) }
       namespace M { constexpr int h(double) { return 2; } using N::h;  constexpr int g() { return h(1L); } }
   Ghost 1; erased 2 (EDG, clang, g++). It needs a tag of the name in N: without one the erased using-declaration does not compile, or the new rule refuses it. The tag exception of `check_using_not_spec_only` lets it through, also with a using-directive (t19).
   It also fails the other way: `requires { M::h(t); }` is silently true for false (t21) or false for true (rnd/2_2201), because the template binding binds the friend's projection.
   Random differential with tags, friends, ghosts, using-declaration chains and using-directives (rnd.py, CM, 13,500 programs): every silent difference has a namespace with a tag, a hidden friend and a ghost of the name (about 12 read by hand, the rest by the generator's feature list); the two others (rnd/2_2558, 3_4310) are EDG's erased program differing from clang, the ghost one agreeing with it.
   **The root is an EDG bug without any ghost** [R: t18]: `using N::h` of {hidden friend, visible function} makes the friend callable by normal lookup (EDG 1, clang and g++ 2). Not run on upstream main.
   **Fix [I, not built]:** in that loop skip a member of a list that `function_is_visible_to_normal_lookup` (or `symbol_is_invisible_friend`) does not see. M::h is then ghosts alone (the name error), and t18 is right too.
   If ordinary EDG behaviour must not change on this branch, skip only when the set has a spec-only member. **Tests:** t01b, t01c, t19, t20, t21 as errors; -ok: {ghost, tag} with no friend (exists), {ghost, friend, real} (t22: its value changes to clang's with the general form).
   Reach: cerastes refuses friend declarations today (encode.cpp:47452, "M7"), so this blocks the session that lifts record 0074 item 16 together with friends, as item 1 of the first audit did.

2. **Should fix. Item 4 is open inside a generic lambda in spec-only code.** `declaration_is_in_spec_only_code_block` (attribute.c ~3351) asks `in_spec_only_code()`, which is FALSE there: the lambda's body is scanned under a (prototype) instantiation scope above the floor.
   [R: q/y01 (not even called), y02, z01, z02 (a ghost variable's initializer), y03 (a contract's argument), y19 (a `weak` prototype)]: `GHOST(void l(int q) { auto z = [](auto x) { extern __attribute__((aligned(64))) int v; }; })` then `extern int v;`: `__alignof__(v)` is 64 for 4, silent, all modes.
   The same cause lets a statement expression into a lemma (y18; `in_spec_only_code_proper`, expr.c:30090). The comment "Spec-only code itself is never in a template, or in the instance of one" is false for it.
   **Fix:** refuse a generic lambda in spec-only code and in a registered attribute's argument outside a template, or tell the lambda's own instantiation from a template's; else list it. cerastes refuses it today [R: c/c3, `cerastes-generic_lambda_in_annotation`; c/d1, `cerastes-ghost`, record 0074 item 16].

3. **Should fix. Item 4 is open for a friend function declaration in a local class.** A class scope is no block, so `is_block_extern_decl` is not set (decls.c ~10823); a friend that is a member function does not reach `decl_routine` at all (class_decl.c ~12405-12470).
   [R: y04, y06, z03 (CM only; --g++ refuses the unqualified-lookup form), y05 (after `using ::f;`), y09 (a static member): all modes for the last two]: `struct L { friend __attribute__((weak)) int ::f(int); };` in a lemma: `__builtin_constant_p(&f != nullptr)` is 0 for 1, silent.
   **Fix:** the same error where class_decl.c handles a friend function, under `declaration_is_in_spec_only_code_block()`. Tests: y04, y05, y09, z03. cerastes refuses it today (local type in a lemma) [R: c/d2].

4. **Should fix, text (ext_intf.rst).** (a) "A using-declaration ... of a name that a class of the namespace has too, is not an error: the uses of the name are checked": false until 1 is in; so is "Two differences ... are not seen". (b) "Two declarations are not refused": there are four (2 and 3).
   (c) The listed one, a function declared in a lambda of a template's contract, is described only as "not refused"; it CHANGES real code (z04: `weak`, silent, all modes). The text should say so and that the client must refuse it (cerastes does: a lambda body that is not a single return [R: c/c3]).

5. **Note.** decls.c, `check_using_not_spec_only`: "Spec-only code cannot have a using-declaration" is false (a lemma's body can); harmless, the name stays in the block.
6. **Note, false refusals, hard errors:** a ghost and a tag of its name, one in a namespace and one in its inline namespace: '"h" is ambiguous' (rnd/1_158, 1_298, 1_508), also inside a requires-expression. The class of item 8 (l01 to l03) of the first audit; right to stay.

## The briefing's questions
1. Closed [R]: a01, a02 (g and gt), a09, a11, m02, b01, b02, b03, n01, g07, i01 to i04 are errors in every mode; c04 is the same in ghost and erased.
2. Right in every form I tried, but for 1: friend later declared at namespace scope, before and after (s07, s15, y13, y14); friend template (s06, y13); through one or two using-directives and inline namespaces (s01 to s06); block-scope declaration (s08, s09); `extern "C"` in two namespaces (s11, s12); builtins (s13, s14, y15); later functions in signatures (s16, s17).
   A friend in a local class needs a prior local declaration: EDG, clang and g++ reject the program without one (s10).
3. The condition is right: no accepted using-declaration of ghosts alone whose erased form compiles. Refused: nested, reopened, unnamed and unnamed-inline namespaces, linkage blocks, global scope, alias, chain, list, block in a template, ghost variable, invisible tag, tag in the nominated namespace (t02 to t09, t13, t23, t24, t26, t29, y16, y17).
   A later directive: the erased program does not compile (t11); late-scanned, it is the name error. The hole is 1: ghosts and a friend, with a tag. Mixed sets by using-declarations: same values (t10, t12, t25, t30).
4. No such context found [R]: d01, d02 and 65 new lines (v01) give the name error on exactly the parent's lines, in 3 modes. `expr_error_should_be_issued()` is only `expr_stack->suppress_diagnostics` (exprutil.c:7704).
5. Refused: prototype, `extern`, nested block, `for` and `if` headers, typedef, decltype, typeof, trailing return, second declarator, a local class's member body, a plain lambda, a statement expression in a lemma, C's forms. Open: 2, 3 and the listed two. No form that ghost code needs is refused; `T0 t();` (vexing parse) is, rightly.
   A statement expression with a declaration in `r_pre` is the known assertion at decls.c:3730.
6. See 4.

## Reproduced, and not
[R] The new tests on the parent and the tip: using-name 0/10 then 10/10, mixed-friend 0/6 then 6/6, block-extern 0/8 then 8/8, -c 0/3 then 3/3; the -ok files, inst (9) and names (28) pass on both. No change of il_def.h, no `cerastes` in an added line, no attribution trailer. The audited cpfe is byte-identical to bin-a07ced0d7c.
Not looked at: cpfe-cp, edgy and recordings, case 7's recording itself, the lane's differentials (not rerun), modules, --microsoft, C++23/26. The fixes proposed here were not built.
The cerastes runs used m5b's build (session 1's pin), not a build with these commits.
**Two slips against common.md:** my control c/d0.cpp was accepted, so `cerastes verify` started Silicon for 2 s (its --timeout; my environment override did not reach the driver); nothing is left running. I ended one hung `sed` of mine with `pkill` on its exact command line, not by pid; it matched only that process.

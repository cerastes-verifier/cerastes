# Second re-read of Part O's fixes: 6cf63d29dd..088471cc57 (branch m5b-o3), 2026-12-24

**Verdict: the three code fixes are right: findings 1, 2 and 3 of the last re-read are closed. NOT yet for the text: the list in `ext_intf.rst` is not complete.
Two ways are missing in which ghost code changes real code with no error (1 and 2 below). Both are older than Part O: tip2-bin gives the same (six probes run there). Text closes both for this branch.**
Probes: `q/` beside this file, run with `cmp.py` (ghost against erased, in CM, --g++, and --g++ with the late scan; clang++-21 and g++ for the erased one).
"Silent" = another value in the ghost program and no error. [R] = run or read here, [I] = inferred.

## Findings

1. **BLOCKING (by the briefing's rule: silent and not in the list). An instantiation that spec-only code or a contract makes first is kept, and real code then uses it.**
   ext_intf.rst 5698-5706 says that, apart from the declarations, only TWO differences are not seen, and knows an instantiation only as one that declares a friend. The friend is one case of many:
       template <class T> constexpr bool isc = requires { sizeof(T); };
       struct Y;  [[edg::r_pre(!isc<Y>)]] int k(int);  struct Y { int a; };
       bool b = isc<Y>;      // false; true without the contract (EDG, clang, g++)
   [R, silent in all modes unless noted]: a trait class (e01), a variable template (e02), a concept (e03), in a contract (e04), a contract of a member function that asks about its own class (g08);
   a function template that a constant evaluation needs, before a better overload is declared (e05), a class template's member likewise (e06), a constrained partial specialization (j07);
   a partial specialization declared after the ghost use (j04, j05, j06: EDG gives no error); a block `extern` with attributes in the body of the instantiated template (f08, CM only).
   An explicit specialization declared after the ghost use is an error (j01 to j03).
   With cerastes's own attributes, m5b's front end (session 1's pin): `requires(!isc<Y>)` and `ghost(bool gb = isc<Y>)` flip a later static_assert (c/c1, c/c2), and so does
   `CERASTES_REQUIRES(a > 0 || std::is_convertible_v<D*, B*>)` before B and D are defined (c/c6c; the program without the contract compiles, c/c6b).
   **Whether cerastes refuses it: not determined.** The encoder reads a folded constant's written expression and refuses a variable template (encode.cpp 17879, "M5") and a static data member (17875, "M7") [R source, I for the effect].
   To settle: `cerastes verify c/c6.cpp`. `g` ensures 0 and returns 1 when built with clang or g++ [R]: "verified" would be a wrong program at today's pin.
   Those refusals are what M5 and M7 lift, so this needs a rule before templates are accepted.
   **Fix now:** the text (below). **Later [I, not built]:** an error when real code uses a specialization, or a concept's cached value, that was first made from spec-only code or an attribute argument and whose arguments named a class incomplete then
   (e01 to e04, g08); the overload and partial-specialization forms need another rule, or a second front-end run without the annotations, compared by the client.

2. **BLOCKING by the same rule, text only. A pragma in spec-only code or in an attribute's argument acts on the code that follows.**
   [R]: `GHOST(void l(int q) { _Pragma("pack(1)") int z = 0; })` makes a later `struct { char c; int v; }` 5 bytes for 8 (e07; f04 in C; f15 in a contract); `_Pragma("weak f")` (e09); `_Pragma("pop_macro(\"V\")")` (f12).
   clang++-21 and g++ given the same text, annotation included, ignore the pragma in e07, f15 and f12; `weak` (e09) they do apply, so that one differs only where the annotation macro expands to nothing.
   A `#pragma pack(1)` line inside the attribute's parentheses (e08; f05 in C): 5 for EDG, 8 for clang and g++, which were given the very same text, attribute included.
   The section "Preprocessing Events" gives `_Pragma` to the client; a `#pragma` line is no such event, and the spec-only section names neither.
   cerastes looks for `_Pragma` in annotations (annotation_checks.cpp 1964 ff., record 0074 item 18) and refuses packed structures (encode.cpp 47957) [R source]. A `#pragma` line inside an annotation: not determined (a must-fail test would settle it).

3. **Should fix, text.** (a) Second bullet: add "or a friend function of a local class"; the friend in a generic lambda of a contract is silent too (k01).
   (b) Third bullet: say "class, structure or union", and that a friend class declaration counts (c12, k02); a member class (g04) and a class named through a using-declaration (g11) behave the same. An enumeration and a template's specialization are not affected (f01; g02, g03, g05).
   (c) Line 5698, "Apart from those declarations, two differences ... are not seen": do not count them: the sentence was false in the last round and is false now.

**Proposed text for 1 and 2:** "Spec-only code and the arguments of registered attributes instantiate templates as any code does, and an instantiation (or the value of a concept) is kept: where the program would have
made it later, after a class is completed, a function is overloaded or a partial specialization is declared, code gets the earlier one. A friend that it declares is one case. Nothing is diagnosed.
A pragma in spec-only code or in such an argument (`_Pragma`, or a `#pragma` line between the parentheses) takes effect for the code that follows; another compiler can ignore it there. The embedding program must refuse both."

4. **Note, the attribute on an elaborated type specifier** (the lane's open question): reproduced (e14, e20, c12, f02 in C, g04, g11). It is listed, so not blocking. I agree with the lane that the front end should refuse it: it is the same class as findings 2 and 3 of the last round.

## The briefing's questions
1. **Closed [R].** t01b and t21 are errors; t01c, t19, t20 have the erased value. Error also: chain with the ghost in M or in K (a02, a03, a16), ghost in an inline namespace (a06), `using ::h` (a07), block and template block (a08), friend of a class template (a10), a list (a15), a using-directive to M (a17), a later namespace-scope declaration of the friend (a09).
   *A projection of a friend made earlier* is visible and is NOT skipped: N {friend, real}, `using N::h` in M, a ghost in M, `using M::h` in K (a19). Ghost and EDG's erased program both select the friend, clang and g++ the real function: this is EDG bug 0034 alone, the ghost changes neither reading.
   Where the set has a ghost and a real function, the ghost program has clang's and g++'s value and EDG's erased one does not (t22, a20 in K3, a21, a22): the ghost moves EDG to the right reading. (a20 in K2, whose friend came through a using-declaration made before the ghost, is bug 0034 alone, as a19.)
   A ghost and a friend of one signature: an error in both orders, no assertion (a12, a13). Attributes on the using-declaration: a14, CM only.
   Random differential (`rnd.py`, namespaces reopened, chains, blocks in templates; CM; seeds 9101 to 9103, 15,500 programs): 19 silent differences, no crash; in 18 the ghost value is clang's.
   The 19th (9102_1115) is a program that clang and g++ reject; reduced (m01, m02), ghost and EDG's erased program agree, and clang agrees where it accepts the program (m02). tip2-bin gave the name error there, the new build does not: with the friend left out, one function of the program is left and the template binds it, the documented rule (m03).
   The other differences are errors of the ghost program. Of the 75 older probes only t22, y03 and z04 are silent, as the lane reports.
2. **Right [R].** Seen: operator (c01), a class two deep (c02), a template-id (c06), a member function (c07), a friend by a function typedef (c13), a lambda in a contract (c08). A friend function template is EDG's own error in a local class (c05), and a class in a ghost variable's declaration is refused as a form (f09, f10).
   No false refusal: a local class of a real function with contracts (d01), friends and generic lambdas in templates that ghost code instantiates (h06). A friend definition: not run.
3. **Closed [R].** Refused: init-capture, default argument, template-parameter list, inside an ordinary lambda, pack, constrained, `sizeof` and `decltype`, template argument, a local class's member and member initializer, a ghost variable (namespace and block), a lemma's contract, a lemma that is itself a template (b01 to b21).
   An ordinary lambda in a lemma or a namespace-scope ghost variable is accepted (b18, h02, h03). In a block's ghost variable it is refused, on the parent too (h01, h04).
4. The list is true but for 3; not complete: 1 and 2. I looked further and found nothing in: literal operators, `operator!=` against rewritten `==`, deduction guides (all refused), range-for, using-declaration attributes in a lemma, typedef attributes, opaque enumerations, visibility pragmas (i05 to i09, f06, f07, f13, e12, e17). That is no proof of completeness.

## Reproduced, and not
[R] The lane's failure counts, tip2 then new: using-friend 7/0, -ok 4/0, friend 5/0, -ok 0/0, generic-lambda 6/0, -ok 0/0; eleven neighbouring files pass on the new build. No change of il_def.h, no `cerastes` in an added line, no attribution trailer; bin-088471cc57's cpfe is byte-identical to bin-final's.
Not looked at: cpfe-cp, edgy and recordings, ghdiff, a documentation build, modules, --microsoft, C++23/26, `cerastes verify` (forbidden here). Fixes proposed here were not built. Nothing of mine is running.

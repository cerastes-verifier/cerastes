# Audit Q (M5b session 1): fork commits 19d5ffbaba, fe010cf33c, 3c2c9532db (`c7c4769bca..m5b-q`)

Auditor: soundness-auditor, one round, 2026-12-23 03:46Z to 04:17Z. Read only; nothing written outside
`/tmp/claude-1000/s/398352668150/scratchpad/audit-q/` (probes `p/`, summaries, copies of the two binaries).
Marks: [R] = I ran it or read it in this session; [I] = inferred.

## Verdict
**No blocking finding. Commit Q passes with four should-fix items and four notes.**
On no path that I could build was a function with the mark evaluated (or its instance created) before the mark:
every probe either gives the error, or the marked routine is one that nothing used before.
The audit's question ("can a use precede the first marked declaration without the error?") has three answers
"yes, by the letter", none of which reaches a wrong verification that I could show: F1 (a hidden GNU builtin in C),
F2 (template bodies in cerastes's own mode, where the table and two test cases say "error" and the front end
accepts), F3 (an abbreviated function template that EDG does not link to its long form).
**One limit of this audit:** every probe ran on the lane's STOCK build. Cerastes's configuration
(`cmake/EdgFrontEnd.cmake` 49-76: `ALL_TEMPLATE_INFO_IN_IL=1`, `DEFAULT_INSTANTIATION_MODE=tim_used`,
`INSTANTIATE_TEMPLATES_EVERYWHERE_USED=1`, ...) was not run: no such build exists in this session. `-tused`
approximates its instantiation mode. What that leaves open is said in F1 and F2.

## Findings

### F1. should fix (fail-open against T-Q row 9; C only; cerastes's C mode included) [R]
A `__builtin_*` function that was used and is then declared with an INCOMPATIBLE type takes the flagged attribute
with a warning only:

    int x = __builtin_abs(-1);
    [[edg::r_first]] long __builtin_abs(long);   // warning "declaration hides built-in function", rc=0

`p/b06.c`, `--c23 --clang_version=210108`; also `--c17 --gnu_version=150000` and `--c17 --clang_version=210108`
(`p/e24.c`). `--il_display` (`p/b06.il`): two routines `__builtin_abs`, the call bound to the first, the registered
`r_first` on the second.
Path: `check_incompatible_routine_redecl`, `src/decls.c` 8435-8440 (`is_gnu_builtin_function(rp)`: a warning,
`*linked_redecl_error = TRUE`, `compat = TRUE`); `decl_routine` then forces a new symbol and routine (10235-10244)
and reaches `dps->declares_new_routine = TRUE` (10359-10361 or 10389-10392; the `else if` of 10365, which is the
branch that leaves the bit unset, is skipped because `linked_redecl_error` is TRUE).
T-Q row 9 ("predeclared ... used before: error", "a predeclared routine is never new") and `ext_intf.rst` ("the
builtin functions of the GNU modes, whether or not it was used before ... come first") are true only of a
compatible redeclaration (`[[edg::r_first]] int __builtin_abs(int);` is the error, `p/b02.c`).
Why not blocking: the earlier call is bound to the builtin's own routine, and the marked routine is a different,
new one that nothing evaluated. In C++ the same text is an overload or an error in every mode tried (`p/b07`,
`b08`, `b20`-`b23`). A user-declared library name (`abs`, `strlen`) is not this path: an incompatible redeclaration
is an error (`p/b03.c`, `b05.c`), and after an implicit declaration it is the Q error (`p/e22.c`, `e25.c`).
**Not determined:** what cerastes does with a user declaration of a `__builtin_*` name (two IL routines of one
name); clang itself refuses that redeclaration. Settles it: `build/cerastes verify` on the two lines above with
`cerastes::pure` at the assembled tip.
Fix: do not set the bit on the forced-new routine when a linked symbol was dropped (`linked_redecl_error`), with a
`-c` test case; or word row 9 and the documentation as "a compatible declaration".

### F2. should fix (table, tests and documentation; fail-closed in every probe) [R]
**In cerastes's mode the body of a function template is not looked at where the template is defined, so the
"template body" rows of T-Q do not hold there, and two of the committed error cases are ACCEPTED.**
`GH-first-decl.sft.cpp` with `--c++20 --clang_version=210108` instead of `--c++20` (copies in `audit-q/cm/`):
cases 12 and 19 give rc 0 (30 of 32 pass):

    template<class T> void t(T);                      // case 12 (row 4, "a non-dependent call in a template definition")
    template<class U> void g(U) { t<int>(1); }
    template<> [[edg::r_first]] void t<int>(int);     // strict: error; cerastes's mode: accepted
    template<class T> void h() { void k(); k(); }     // case 19 (row 7, "also in a template body")
    [[edg::r_first]] void k();                        // strict: error; cerastes's mode: accepted

Also accepted there when the template is USED before the mark and its body generated at the end of the
translation unit, with `-tused` too (`p/m12.cpp`, `p/m13.cpp`; strict mode: the error), and for a call with deduced
arguments in a template body (`p/y01.cpp`: strict mode the error, cerastes's mode accepted).
What I checked to call it fail-closed [R]: nothing is evaluated from an unscanned body; an instance that IS
generated early (a constant expression needs it) makes the later mark the error (`p/m9.cpp`, `p/m10.cpp`, `p/y04.cpp`);
a body generated after the mark sees the mark, and an evaluation in it is refused (`p/y05.cpp`, `p/x02d.cpp` with
`-tused`). The other direction: a marked block-scope declaration in a template body, an unmarked definition at
namespace scope and an evaluation: accepted while the template is not instantiated (`p/x16b.cpp`, `p/z13.cpp`: the
function is unmarked in the IL, consistently), the Q error when it is (`p/x16c.cpp -tused`). In strict mode the
same file refuses the evaluation.
An over-refusal follows from the same order (cerastes's mode with `-tused`; strict mode accepts it), `p/z20.cpp`:

    template<class T> void h() { [[edg::r_first]] void k(); k(); }   // the first declaration in the text, marked
    void k() {}                                                       // leaves it out: allowed by the rule
    void u() { h<int>(); }                    // error at line 1: did not appear on original declaration

Why it happens [R: read, and `p/s01.cpp`]: a function template's body is scanned at its definition only when
`nonclass_prototype_instantiations` is set (`src/templates.c` 6295), a mode variable: `--c++20` sets it,
`--clang_version=...` and `--g++` do not (an undeclared name and a bad initializer in a template body: 3 errors in
`--c++20`, none in the other two).
**Not determined (likely the same as the stock build):** cerastes's own front end. Its macro set
(`cmake/EdgFrontEnd.cmake` 49-76) and `scripts/cerastes-fe.sh` do not touch that variable [R], so it should behave as
these probes did [I]; `INSTANTIATE_TEMPLATES_EVERYWHERE_USED=1` may generate a used instance earlier than the end of
the translation unit, which can only turn an acceptance above into the error. Settles it: cases 12 and 19,
`p/m12.cpp` and `p/z20.cpp` through `scripts/cerastes-fe.sh --c++20` at Part E's build.
Fix: (a) T-Q rows 4 and 7 and `ext_intf.rst` say for which modes "in a template body" counts where it is written;
(b) the `GH-first-decl*` files get an option set in clang mode (none of the six runs in a cerastes mode today:
`--c++20`, `--gnu_version=150000` only), with cases 12 and 19 recorded per mode; (c) the pin move's list of flips is
made in cerastes's mode, not from these recordings.

### F3. note (EDG's template matching, not Q's code; fail-closed at every later use) [R]
`constexpr int f(auto) { return 1; } static_assert(f(0) == 1); template<class T> [[edg::r_first_noconst]] constexpr
int f(T);` is accepted in both modes (`p/t10b.cpp`): EDG keeps two templates where GCC and Clang see one
redeclared. Every later call is the ambiguity error (`p/t10.cpp`, `t11.cpp`, `t12.cpp`), so nothing reads the mark,
and the evaluated template is unmarked in the IL. The other spellings of one template are linked and give the Q
error: alias template, renamed parameter, trailing return type, `T const&` (`p/t10c.cpp`).

### F4. should fix (process) [R]
19d5ffbaba has no `src/pending_changes/gh-*.txt` note (the only new one is `gh-first-declaration.txt`); it has the
`ext_intf.rst` paragraph and four test files. Common rule 6 asks for the note "for an interface"; the commit changes
what every later declarator of a declaration gets.

### F5. should fix (tests) [R]
Missing must-fail cases for paths that I had to probe by hand and that the rule depends on: file scope unmarked
first, block scope marked later, plain and hidden by a local (`p/a02.cpp`, `a03.cpp`, `e03.c`); two block-scope
externs with no file-scope declaration (`p/e02.c`); in-class explicit specialization after a reference (`p/t15.cpp`);
a marked friend definition of a class template instantiated after an unmarked declaration (`p/a07.cpp`); members of a
partial specialization (`p/t14.cpp`); `inline`/`gnu_inline` (`p/e08.c`, `e09.c`). All give the error today.
T-Q itself lists GNU multiversioning (a false error when both versions are marked) with no case.

### F6. note [R: read]
`validate_registered_attributes` (`src/attribute.c` 1855-1870) requires `RAF_ENTITY_ATTACHED` for the new flag and a
routine in the target for `RAF_ENTITY_ATTACHED`, so a flagged registration always has `r`. With a mixed target
(`"r|v"`, `"r|p"`, `"r|d"`) the flag applies to the function only and does nothing for the variable, parameter or
field, silently (`check_first_declaration_attributes` is called for `iek_routine` only, `src/decls.c` 791-798); the
documentation says "of a function", which is exact. Cerastes's two users are `"r"`.

### F7. note [I]
`attributes_for_next_declarator` (`src/attribute.c` 6542-6566) tells "was a registered attribute" by
`find_registered_attr_account_entry(ap)`, a lookup by address in an account whose own comment (1200-1201) says the
attributes can be freed before the end of the translation unit. A non-registered attribute allocated at a reused
address would be dropped from the later declarators of a declaration that also has a registered attribute. Not
reproduced; `registered_attribute_was_diagnosed` has had the same dependence since the base.

### F8. note [R]
`GH-first-decl.sft.cpp` matches one alternation of all 32 expected lines in every case; a case passes on any
listed line. The cases are exclusive (`#if TEST_NUMBER`), and the recordings pin the exact text, so this is not
vacuous. Not checked: that Run T's build has `INCLUDE_EDG_TEST_ATTRIBUTES 1` (the `//require` line otherwise
skips all ten files).

## The briefing's questions
- **19d5ffbaba, lost still / given twice / given where it must not be:** not found. Every secondary declarator
  starts in `start_secondary_declarator` (four callers: `class_decl.c` 31611, `declarator.c` 9131, `decls.c` 23021,
  `templates.c` 21514, the last one a rescan of an abbreviated template's one declarator, where the written list
  is still NULL) [R]. `p/l02.cpp` summarized from `--il_display`: namespace, member, static member and block-scope
  declarators each have the written registered attributes exactly once; a declarator whose function already has
  the must-match attribute gets no second copy and still gets the other attributes; a non-registered attribute
  (`[[deprecated]]`) is passed on once [R]. A first declarator that is a field does not go through
  `attach_decl_attributes` (`class_decl.c` 21457-21459), so nothing is captured and the old copying stays; a loss
  there needs a member function that already has the attribute, which an in-class declarator cannot be [I].
- **Is the attribute really not attached after the error:** yes (`p/u01.cpp`): a later repeat is the error again, a
  `static_assert` of the function is evaluated, and the three positions and two attributes in one list each get
  the error [R].
- **Does the flag change anything for an attribute without it:** no. The six `GH-first-decl*` files with the
  flagged test attributes replaced by `r_noconst`/`r_pre`/`r_fn` (`audit-q/xf/`): all 46 error cases and the 7 `-ok`
  cases are accepted, on the lane's build and on a build of `c7c4769bca` [R]. `declares_new_routine` is read in one
  place [R]. (19d5ffbaba changes all registered attributes, by design.)
- **Is an accepted form refused now:** `p/ok01.cpp` (about 60 declarations: repeats, omissions, the three positions,
  members and outside definitions, class templates and their specializations, friends, templates,
  `extern "C"` in two namespaces, typedef-declared, overloads, operators): rc=0 in `--c++20 --clang_version=210108`,
  `--c++20`, `--g++ --c++20`, each also with `-tused` or `-tall` [R]. Marked block-scope first declarations in
  template bodies, instantiated twice: accepted (`p/z01`-`z06`) [R]. Refused: `p/z20.cpp` (F2). Not rerun: the
  lane's multiversioning false error.

## Reproduced [R]
- The ten lane test files on the lane's build (binary copied, `3c2c9532db`), the harness's way
  (`tools/edgyrun.py --compare`): `GH-first-decl` 32, `-ok` 4, `-c` 8, `-c-ok` 2, `-gnu` 6, `-gnu-ok` 1,
  `GH-decl-list-attrs` 6, `-c` 12, `-err` 2, `-ok` 6: all pass, every output equal to its committed recording.
- Fails on its parent, proof 1 (19d5ffbaba): `GH-decl-list-attrs*` on a build of `c7c4769bca`
  (`m/base/bin/cpfe`): `-c` 10 of 12 fail, `.cpp` 5 of 6, `-err` 2 of 2, `-ok` 2 of 6 (one form, two dialects).
  The lane's numbers.
- Fails on its parent, proof 2 (fe010cf33c), by the unflagged twins above: the same 46 texts are accepted without
  the flag on both builds, so each recorded error is the flag's.
- The lane's regression claim: the 112 existing `GH-*` tests that name a registered attribute (811 cases), on the
  build of `c7c4769bca` and on the lane's build: identical output but for the time-of-compilation line of 14 IL
  dumps. `GH-spec-only-empty-decl-c` fails with rc 4 on BOTH builds (not Q's; not looked into).
- `il_def.h` unchanged over the three commits; no `cerastes` string in the diff; the subjects end in `[GH #?]`; no
  trailer.
- The known `--g++` limit of P was left alone, as briefed; `extern "C"` in two namespaces is the Q error in
  cerastes's mode, in `--g++ --c++20` and in `--microsoft --c++20` (`p/a04.cpp`, `x23.cpp`, `x33.cpp`).

## Not reproduced
- The lane's own proof for fe010cf33c (a build of 19d5ffbaba with the three attributes added without the flag,
  "44 of 44"): no such build exists and I built nothing. On the true parent the files fail trivially (unknown
  attributes).
- The step fe010cf33c -> 3c2c9532db ("the two new `-gnu` cases are accepted on fe010cf33c"): no build of fe010cf33c.

## Probes that give the error, as the rule wants [R]
C++ (`--c++20 --clang_version=210108`; templates also `-tused`): redeclaration after an evaluation (a01); file
scope then block scope, also hidden by a local (a02, a03); `extern "C"` in two and three namespaces and block forms
(a04, x23); in-class explicit specialization after a reference (t15); friend template made by a class template
instance (a06); marked friend definition instantiated after an unmarked declaration (a07); inline namespace,
namespace alias, using-declaration, using-directive (a08, x06); hidden friends found by ADL, plain and of a class
template (x04); member template, members of a partial specialization, member template of an explicit class
specialization (t13, t14, t16); constructor, conversion template, `operator()` outside (x10); specialization after
`noexcept`, `sizeof`, a requires-expression, an address, a default template argument (x02); `operator new`/`delete`,
`__builtin_abs` with its own type (x25); lambda bodies in `decltype`, a requires-clause, `sizeof` (x16e, x16f);
`static` after a block extern (x01); two block externs, a deleted function, `decltype(f) f`, a default argument
added, `noexcept(false)`, `extern "C++"`, an inline namespace reopened (r01: the Q error each; its qualified
specialization and its friend of a member are refused by EDG's own errors); `strlen` folded through GCC's implicit alias, then marked (c01).
C (`--c23 --clang_version=210108`): e01-e05, e07-e11, e20, e22, e23, e25 (static after block extern, two block
externs, hidden by a local, `overloadable`, inline, `gnu_inline`, statement expression, implicit declarations; an
implicit declaration is a warning in this mode, so row 8 is live for cerastes).
The other direction holds: a marked first declaration followed by an unmarked definition from another path keeps
the mark and the evaluation is refused (x16a, x21, x30, x31, c02, x02b).

## Not looked at
GNU multiversioning; SVR4 and Microsoft C superseded externals; `microsoft_specialization_redef`; C++20 modules;
several translation units (`trans_corresp.c`); precompiled headers; EDG's own harness, expectation logs, x86_32;
the C and C++ generators; cerastes itself (walker, tool, the pin move's flips). No build was made.

# Audit F, report 1 (soundness-auditor): the fork series `cerastes-fntype` (f6ef17b29e..59c521cb6e) and point 5

Times 15:10 to 15:45 UTC, 2026-12-22. Read-only; probes and their outputs under `build/m4.7/s3/audit-f/` (`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`).
Binaries: the series, `.claude/worktrees/m4.7-fork/build/gcc/bin/cpfe` (worktree clean, HEAD 59c521cb6e); the pin, `$W/build/edg/bin/cpfe` (f6ef17b29e);
both with `EDG_BASE=<fork>/bases/docker/dev-env/gcc`. Runners: `audit-f/cases.py` (one run per `TEST_NUMBER`, 3 at a time, nice 19), `audit-f/ilsum.py`
(a summary of `--il_display`: routine entries, their attribute lists and arguments, each entity's type). [R] = run or read by me, [I] = inferred.

## Verdict

- **The series (merge into the fork's `cerastes`, then the pin): PASS. No blocking finding.** Every refusal of item 12 held in C23 and C++20; nothing more is
  accepted for an attribute without the flag (fork and pin print the same diagnostics); no redeclaration path of a typedef accepted a different list; the
  lists' parameter and result references are right; under its typedef the list is never lost.
- **Point 5 (cerastes at c17d04a6, not the fork): BLOCKING for record 0076 item 8 rule (C), not for the merge or the pin. A wrong program verifies**: two
  structures without a tag (B1 below). With a tag there is no gap of that kind.
- Should fix: 4 (S1 to S4). Notes: 7.

## Blocking

**B1 [R] (cerastes, record 0076 item 8 (C); independent of the series). Two structures without a tag: `verified`, and the check is false at run time.**
`audit-f/p5/this_tagless.c` (25 lines, the smallest I ran):

    typedef struct { int v; } A;
    typedef struct { int v; } B;
    B* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
    A* where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static A s; return &s; }
    int use(void) { B* a = get(); a->v = 1; A* q = where(); q->v = 0; CERASTES_CHECK(a->v == 1); return a->v; }

and the other file, `audit-f/p5/other_tagless.c`: `typedef struct { int v; } C; C* where(void); C* get(void) { return where(); }` (one type; C 6.2.7p1 calls
it compatible with A and with B of the first file; no cast).
- [R] `timeout 300 nice -n 19 build/cerastes verify audit-f/p5/this_tagless.c --std=c23`: exit 0, "verified (2 functions; ...)" (`p5/this_tagless.out`).
- [R] The other file: `gcc-16` and `clang-21`, `-std=c23` and `-std=c17`, `-Wall -Wextra -pedantic -c`: no diagnostic, exit 0.
- [R] The pair linked with a `main` that prints `use()`: gcc-16 and clang-21 at `-O0`, `-O2` and `-O2 -flto`, `-Wall -Wextra`: no diagnostic, and
  **"use() returned 0 (the check claims 1)"** in all six builds. Neither compiler treats the two types as not aliasing.
- [R] Control (`p5/this_control.c`: `get` returns `A*`): `error: check: this `check` may not hold` at line 24, exit 1. So the verdict above comes from
  the type test alone.
- **With a tag** (`p5/this_tagged.c`, `struct P` and `struct Q`): [R] cerastes also says verified (exit 0), but the other file cannot be written the same way:
  `struct Q* get(void) { return where(); }` is an **error** in gcc-16 (`-Wincompatible-pointer-types`) and a **warning** in clang-21, since across files a
  structure with a tag is compatible only with the one of the same tag. Through `void *` (`p5/other_tagged_void.c`) there is no diagnostic, but then
  [R] gcc-16 and clang-21 at `-O2` and `-O2 -flto` print "use() returned 1": both treat `struct P` and `struct Q` as not aliasing, so the program has
  undefined behaviour as they read it and cerastes's conclusion is the compilers' own (`-O0` prints 0). That route exists for any two types and breaks the
  declared contract (`owns(*r)` at the declared type): it is the standing assumption about functions defined elsewhere, not rule (C). [I]
- **On the base of the row** [I, from the rule; no build]: before the row a method without a body had no output covered by a `static` local at all
  (0052 item 2a as it was), so the caller concluded `a != &s` whatever the types: this program verified there too, as did the same-type control (Audit X,
  W1). Not a regression: it is what (C)'s type test leaves open.
- **Narrowest fail-closed rule** [I]: in (C)'s type test, read two structure types without a tag (and two union types without a tag) as one type when
  their member lists correspond: the same number of members, in order, each pair with the same name, the same bit-field width, and types the test itself
  reads as one (recursively; integer types by width as today, a structure with a tag only by identity). That is C's compatibility across translation units
  restricted to types without a tag; such a match is never listed by the cover, so the local is refused at its declaration, as `int`/`unsigned` is. It
  must apply to sub-objects and at any pointer depth, as (C) already walks. Wider and simpler: any two tagless structure or union types count as one.
  C++ gives a tagless structure in a typedef a name for linkage, so the rule is needed for C only [I, not run].
- Not determined: (1) unions, a tagless structure as a member of the local, and an array of them: reasoned from the rule, not run. (2) C23's tag
  compatibility (N3037): a second `struct P { ... }` of the same tag and members in an inner scope is compatible with the outer one in C23; whether
  cerastes holds them as two types and a method without a body can name the inner one was not probed (a contract stands only at file scope, where the
  inner type cannot be named, so I expect no route: a probe with a structure declared in a parameter list would settle it).

## Should fix

**S1 (the reader, Part B; record 0076 item 1 and §5.16 should say it). A routine entry that carries the list is reachable without its typedef.** The
implementer's list covers where the list is lost; it does not say where a **copy that keeps it** appears. [R] `audit-f/d9.c`, `d6.c`, `d7.cpp`, `d5.c`
(`--il_display`, C23 and C++20, clang mode):
- `F *p __attribute__((noreturn))`, also `const`, `warn_unused_result`, `nonnull`, `alloc_size`, `[[gnu::const]]`, and the attribute in front or after `F`:
  the variable's type is `int (*)(int)` over a **new** `tk_routine` entry that carries `r_tpre`, no typedef on the way (`pure`, `nothrow`, `malloc`, `cold`,
  `unused`, `deprecated`, `weak`, `aligned` keep `F *`).
- `typedef F NF __attribute__((noreturn)); NF *q;`: **a second typedef whose own routine entry carries F's list.** "Typedef over a routine entry with a
  list" therefore does not identify the typedef that declared the contract.
- `struct S { F mf; };` (C++): the member function's routine type `int (S *, int)` carries the list.
- Composite types hand out F's own entry without the typedef: `extern int (*v2)(int); extern F *v2;`, `extern F *v3; extern G *v3;` (G's entry),
  `void f1(F *p); void f1(G *p);` (the parameter: `declared_type` NULL, type over F's entry), `F *f2(void); G *f2(void);`.
Can the reader tell? Yes: the list is on the entry it reaches. So the reader must (1) look at the attribute list of **every** routine entry it reaches,
under a typedef or not (Part A's `fn_type_of_routine` already does: `encode.cpp:25810`, and by its flag tests at `:25788-25808` the `noreturn`,
`const` and `warn_unused_result` copies are refused today: read in the code, not run); (2) take K only from the typedef whose own declarator wrote the list (the attributes' positions lie in that
typedef's declaration), and **refuse** any other entry with a list, never read it as a plain type: read as plain, `extern F *p __attribute__((nonnull));`
would drop a written `requires` and a call through `p` would verify with any argument. Each form above wants a must-fail test in Part B. The fork needs
no change for this.

**S2 (record 0076 item 12 and P94 (d): the list of merged lookups is short by two).** [R] `audit-f/d8.cpp`, `d7.cpp`, `r1.cpp` cases 41 to 43, no
diagnostic in any:
- two using-directives: the **last** directive's typedef is the type (`using namespace N; using namespace M; F *c;` is `M::F`; reversed, `N::F`);
- **two using-declarations in one scope** (`using N::F; using M::F;`): the **first** wins; not in the record;
- **an inline namespace and its parent** (`namespace N3 { inline namespace I { typedef ... F ... x > 0 } typedef ... F ... x > 1 }`, `N3::F *c;`): the
  **inline namespace's** wins; not in the record;
- a typedef, then a using-declaration of another: the typedef wins.
The variable's type names one typedef, so the reader **cannot tell** from the IL that another one of the same name and another contract was in reach.
Inside one unit this is sound [I]: every use has one K, and the K comparison of item 3 refuses any mixing. Across units it rests on both units writing
the directives in the same order (the standing assumption about declarations of other units). Decide in Part B whether "a use of such a name is refused"
can be built at all (the reader would have to find the second typedef itself), else say so in the record and the Verifying page. C has none of this.

**S3 (the fork's tests: refusals that hold and that no test pins).**
- The **flagged** attribute on a declarator that is not a typedef's (the orchestrator's addition; results below): `GH-typedef-fn-err` has typedef forms,
  a template argument and a cast only. A variable, a parameter, a member and an array of pointer-to-function type, a function returning a pointer to
  function (inner and outer list), a compound literal, `_Generic`, a block-scope function declaration: all refused today because
  `declares_typedef_function_type` demands `sc_typedef` (`declarator.c:76-95`), and nothing would fail if that were relaxed. `audit-f/q1.c` and
  `q1.cpp` hold the cases.
- Redeclarations whose lists read the same and bind differently: a parameter that shadows a global in one declaration only (`r1.cpp` 14), the same
  name found in another scope (13), two parameter names swapped (22), the result against a parameter (16), the second parameter against the first (21).
  All refused today (`equivalent_attributes` compares the bound trees); the tests compare different texts only.
- Also unpinned and held: a typedef in a `for` or `if` init, in a lambda, in an anonymous union, `typedef F0 G [[a]]`, `__typeof__(int (int x) [[a]])`,
  the result name not visible in the next attribute (`d4.cpp` 19, 20).

**S4 (`internal/upstream/attribute-registration.md` §5.16, last paragraph).** Add the copies of S1 (a GNU type attribute on a declarator or on a second
typedef copies the function type **with** the attributes; a member function declared with the typedef has them on its type) and the two lookup routes of
S2. Its other statements I reproduced (below).

## Notes

- N1 [R] Accepted forms the reader has to identify or refuse itself (all are the accepted position, the list on the typedef's own entry): a variadic
  type, `noexcept(false)`, `const` and `&` qualified function types, a result that is a pointer, a reference, `const int`, `_Atomic int`, a function
  returning a pointer to function written with a trailing return type (`typedef auto F(int x) [[a]] -> int (*)(int);`: the list is F's), a variable-length
  array parameter, an explicit `this` parameter in GNU C++ mode (warning only), `__extension__`, `inline typedef` (clang and GNU C: warning only),
  a GNU attribute beside the list (`unused`, `aligned`, `deprecated`, `noreturn` go on the typedef; **`may_alias` and `vector_size` go on the routine
  entry's own list** beside the contract), an unknown `[[foo::bar]]` in the same brackets (warning), an anonymous or inline namespace, `extern "C"`,
  `export` in a module interface unit. In the arguments: a lambda, `x++`, `x = 1`, a `requires` expression, `noexcept(x)`.
- N2 [R] `typedef int F(int x) [[a]] ; typedef F F __attribute__((noreturn));` is accepted (the lists are shared) and the typedef keeps its first type:
  the `noreturn` is dropped. Dropping it only weakens what a caller may assume.
- N3 [R] Equal values compare equal: two enumerators of one value, `sizeof(int)` against `sizeof(unsigned)`, `'a'` against `97` in C are accepted as the
  same list; an enumerator against its literal, `0u` against `0`, `x > 0` against `0 < x` are refused. The contract is the same in each accepted pair.
- N4 [R] A block-scope typedef without a list hides a contract typedef of the same name (`r1.c` 22): ordinary scoping; the local has the plain type.
- N5 [R] In C17 clang mode a macro that expands to `[[edg::r_tpre(...)]]` fails to parse ("unknown attribute "edg"", "expected a ","), while the same text
  written directly is accepted: the pin does the same for `r_pre` on a function (`c2.c`). Fails closed; not the series.
- N6 [R] In clang and GNU C++ modes the body of a function template that is never instantiated is not parsed, so a refused typedef in it draws no
  diagnostic (`a2.cpp` 2); instantiated, it is refused (cases 1, 3, 4 with `--instantiate=used`). No IL exists for the unparsed body.
- N7 [R] Errors #1835 and #3607 are not discretionary: `#pragma diag_suppress`, `--diag_suppress`, `--diag_warning`, `--diag_remark` leave them errors
  (`s1.cpp`).

## What I ran, by point

**1. Every refusal of item 12: held** [R]. `a1.cpp` (60 cases; `--c++20`, with `--clang_version=210000`, with `--gnu_version=150000`), `a2.cpp` (16;
templates, local classes, lambdas), `a3.cpp` (20; a typedef inside a lambda or a statement expression in a default argument, a `noexcept`, another
attribute's argument, an array bound, an enumerator, a template default), `c1.c` (62; `--c23`, both emulations, `--c17`), `c3.c`, `d4.cpp` (30), `m1.cpp`.
Refused with #1835 (or a syntax error where the form is no C or C++): pointer, reference, pointer to member, macro-made pointer, alias-declaration,
`(F)(int)`, `(F(int))`, several names in either order and `, *p`, prefix position, after the type, after the declarator-id, `typedef F0 G [[a]]`,
`typeof` and `__typeof__` of a function type-id with the list, `sizeof`/`_Alignof` type-ids, a template argument, a `for`/`if` init, a block, a lambda,
a parameter list, a structure, an anonymous union, a class template member (also nested, also a local class of an instantiated function template),
K&R and identifier lists, `typedef int F() [[a]]` in C17 (the fork's own test; my C17 cases used a macro, see N5), a parameter of function or
pointer-to-function type inside a typedef, a returned function declarator (inner and outer list), a trailing return type's own declarator, a missing
`;`, `= 0`, `{}`, `asm("...")`, `final`, `alignas` after it (GNU C++ mode: a warning, and the typedef is accepted with its list).
Accepted, and the list sits on the typedef's own `tk_routine` entry in each (`d2.c`, `d3.c`): the plain form, through a macro, `extern "C"` with and
without braces, nested and inline and anonymous namespaces, `__extension__`, `int typedef F(...)`, two attribute lists, and N1's forms.
A module interface unit (`export typedef ...`, `export { ... }`) accepts the function typedef and refuses the pointer; **what an importing unit sees was
not examined** (no IFC to read).

**2. Nothing else accepted: held** [R]. `audit-f/point2-compare.out`: the 60 C++ and 62 C positions with the attribute replaced by `edg::r_pre`,
`edg::r_post(r, e)`, `edg::requires`, `edg::r_fn`, `edg::r_ghost`, an unregistered `[[foo::bar(e)]]`, `[[noreturn]]`, `[[nodiscard]]`, `[[deprecated]]`,
`[[maybe_unused]]`, `__attribute__((noreturn))`, `__attribute__((nonnull))`, each in two modes: **48 comparisons, fork and pin print the same summary
lines in all 48.** `u1.cpp` (20 forms of `r_post`/`r_pre` on functions, members, lambdas, templates): identical on fork and pin in both modes.
**The addition (the flagged attribute on a declarator that is not a typedef's): held** [R]. `q1.c` (48 cases, C23, two modes) and `q1.cpp` (66 cases,
C++20, two modes): the fork with `r_tpre`/`r_tpost` against the pin with `r_pre`/`r_post`, names normalized: **identical in every case** but 47 and 48,
where the outer list is an accepted typedef's and the nested one is still refused. Refused: a global, `extern`, `static`, local, `static` local and
`const` variable of pointer-to-function type, `F0 *v [[a]]`, `(**pp)`, an array of pointers, a parameter of pointer and of function type (named,
unnamed, in a definition, a VLA of pointers), a structure and union member (also inside a variable's or a typedef's declaration), a function returning a
pointer to function (inner list, outer list, both, a definition, a pointer to such a function, at block scope), casts, `sizeof`, a compound literal,
`_Generic`, `typeof`, and in C++ a pointer to member, a reference, a trailing return type, a template argument, `reinterpret_cast`, `new`, a lambda's
declarator, a conversion function, an alias, a variable template, a condition, a `catch`. With `r_tpost` the message is the result-name one. Accepted,
as on the pin: a function declaration (`extern int v(int x) [[a]]`, a definition, `F0 f [[a]]`, `auto h(int y) [[a]] -> int (*)(int)`): the flagged
attribute on a function is unchanged.

**3. A redeclared typedef: held** [R]. `r1.cpp` (56 cases, two modes), `r1.c` (30; C23 three modes, C17 clang), `r2.c` (16; six modes). Accepted:
the identical declaration, parameters renamed, another result name, a macro, `typedef F F`, a second typedef with an equal list then `typedef G F`,
an unnamed against a named parameter, equivalent array spellings in C++, the same list with `__attribute__((unused))` beside it, N3's equal values, `extern "C"` against C++ linkage with the same list in clang
mode (strict mode: "invalid redeclaration"). Refused with #3607: another condition, `0 < x`, one side without a list (either order), one more, one fewer,
reordered, another attribute, pre against post, the bindings of S3, another global, `S::g` against `g`, another callee, another member, another cast, a
macro of another value, a third declaration that differs, through another typedef, `typeof`/`decltype` of a plain function, an alias-declaration (either
order), a reopened namespace, `extern "C"` twice, after a using-declaration, `(F)(int)` and a several-name declaration as the second one (neither can
carry a list), a second one with `__attribute__((noreturn))` and another or no list. A compatible but different type in C (`[]` against `[3]`, `const int` against `int` in a parameter, no prototype, an enumeration against
`unsigned`) is "invalid redeclaration" in every mode. **The typedef keeps the first declaration's entry.** Not compared: S2's four routes.

**4. The lists' content: right** [R] (`d3.c`, arguments printed by `ilsum.py`): a parameter that shadows a global is `param_ref`; the result is
`{1,0}` and the parameters one level up in an `R` attribute, level 0 otherwise; a result named like a global shadows it; a nested function declarator
in a `sizeof` or in a parameter leaves the outer numbering alone (`F7(int x, int cb(int y, int x))`: `cb` is 2, `x` is 1); an unnamed first parameter
keeps the second at 2; `(void)`; an array parameter is the pointer (`sizeof(a)` folds to 8). Refused: the result named like a parameter, a result name on
`void`, on a trailing or deduced return type, the result name used in the next attribute, the typedef's own name inside its list, a capture of the
parameter, `this`, `sizeof(int[n])` ("a parameter is not allowed").
**Copied, composed, substituted** [R] (`d5.c`, `d6.c`, `d7.cpp`): the chain to F's entry is kept by `typedef F F2`, `typeof(F)`, `__typeof__`,
`typeof_unqual(F)`, `const F *` (warning, qualifier ignored), `_Atomic(F *)`, `F *const`, `typedef F *FP`, members, arrays, `F **`, parameters (`F q`:
`declared_type` F, type `F *`), `typeof(*p)`, `typeof(call())`, `auto`, `__auto_type`, `decltype`, references, `W<F>::type`, a deduced `T *` with
`T = F`, `extern "C"`, a lambda's parameter, casts and compound literals. Lost, as the implementer says: the composite of a redeclared variable
(`extern F *v1; extern int (*v1)(int);` is plain; `typeof(v1)` then too), `?:` and `auto`/`typeof` of it (first arm), `F f; int f(int x) {...}` and
`typeof(f)`, a template that rebuilds the type (`sig<R(A)>`: plain). `F *`, `G *` and `int (*)(int)` convert silently at every depth (`G **qq = pp`,
`_Generic` picks `G *` for an `F *`). **The implementer's list is complete for losses; it lacks the copies that keep the list (S1) and two lookup
routes (S2).** For every place, a reader that goes from each declaration's own type and compares source and destination itself can tell, given S1's two
rules; the one place where it cannot is S2, and that is sound inside a unit.

**The implementer's claims** [R]: the fork's 11 test files with an adapted copy of its runner (`audit-f/sft_local.py`; exit status and regexes, not the
recordings): **59 of 59 cases pass on the tip** (3, 4, 1, 2, 3, 24, 11, 1, 8, 1, 1); on the pin's `cpfe` they fail but for the three cases that pin old
behaviour (`-err` 16, `-err-c` 1, `-result-err` 4), as the report says. No `src/il*` file is touched (`git diff --name-only`), so §5.16's "no IL layout
change" holds. [R] `scan_attr_result_binder` and `init_post_func_attr_context` (attribute.c:3606-3625, declarator.c:96-131) read as the report says.

## Not reached

The two EDG suites, cerastes built against the series and the `.rto` recordings under `edg-docker-test` (not mine); `cpfe-cp` and a 32-bit
configuration; Microsoft mode; an importing module unit and header units; point 5 in C++ mode, with unions, nested tagless members and arrays.
No state file kept: the briefing limits my writes to probes and this report. No process of mine is left running.

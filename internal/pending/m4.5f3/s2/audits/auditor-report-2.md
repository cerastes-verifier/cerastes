# Audit F (M4.5f3 session 2): the EDG fork series for ghost code. Auditor report 2

Round: 02:25 to 02:46 UTC, 2026-12-11, local only. Series `cerastes-ghost` = `a338c80771` (fork worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`), binaries `build/m4.5f3/s1/edg-fork/stock/bin/{cpfe,cpfe-cp}`
(dated 20:46 EST, after commit 8). Probes, runners and outputs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-f/`
(`pN.txt` = the programs, `pN/<name>.out` = the front end alone, `--no_code_gen`; `gen/` = code generation and IL; `series/` = the series' own tests rerun).
[R] = I ran or read it (file named), [I] = inferred. Nothing edited, built, committed or checked out; no process of mine is running.

## Verdict: BLOCKING

Six ways in which EDG, at the series' tip, accepts without any diagnostic what item 14 says is an error, or lets ghost code change what
real code means or what the generators emit. Item 18 (i) ("no code can name a spec-only entity, so no ghost declaration changes what code
means") is therefore not true of the mechanism as built. **None of the six is shown to reach `cerastes verify` today**: four are behind
independent refusals of today's subset, which I ran (templates, constexpr functions, new-expressions, the `cleanup` attribute); B1 and B4
depend on Part E's readers, which do not exist yet (not determined, see each). Then 6 should-fix and the notes. Attacks 5 and 6 held;
attacks 1 to 4 each have a break.

## Blocking

**B1. A ghost `using`-declaration at file or namespace scope is accepted and marks the REAL entity spec-only.** [R]
`src/decls.c:21339-21352` (`attach_spec_only_attribute`): `il_entry_for_symbol(dps->sym)` follows the using-declaration to the existing
entity, `dps->prev_type` is NULL, so the copy of the attribute is attached to it. The comment at 21327-21329 ("a declaration that exists is
never changed to be spec-only") and item 14 (i) (`using` refused) are both false here.
- `p6/v01_using_marks_real.cpp`: `namespace M { int v = 1; int h(int x) {...} } int before() { return M::v + M::h(1); }` then
  `[[edg::r_ghost(using M::v)]]; [[edg::r_ghost(using M::h)]];`: rc 0, no diagnostic.
- `gen/v01_using_marks_real.int.c` (C generator): `M::v` and `M::h` are not defined; `before()` still reads `_ZN1M1vE` and calls `h(1)`.
  `gen/v01_using_marks_real.out.cpp` (C++ generator): `namespace M { }`, and the two `using` lines are written out.
- `p6/v02`, `p5/u01`, `u04`, `p6/v06`: a later real use of `M::v`/`M::h` is "is spec-only" (so the mark is on the real entity).
- Refused correctly: `using namespace` (u03), `using enum` (u05), a using-declaration of a type (u06), in a block (p1/s01 line 3),
  out-of-class member and qualified definitions (v03, v04), an explicit specialization (v05).
- Reach in cerastes: a real function becomes a "lemma" and a real variable a ghost variable in the IL. Not determined (Part E unwritten);
  item 13 (file scope = one function definition) and item 16's body rules would refuse most shapes [I]. Settle: fix in the series (refuse
  when the declared symbol is not an entity this declaration created), with a test in `GH-spec-only-file`.

**B2. The name check is dynamic, so real code compiled while spec-only code is being scanned may name ghost entities.** [R]
`src/attribute.c:3025-3049` (`spec_only_code_depth`), `:3697` (raised for the argument of EVERY registered attribute), consulted at
`src/expr.c:40649,40860` and `src/il.c:24777`. A template instantiated (or a variable template / static member initialized) for the first
time from ghost code, from a lemma body, or from a contract attribute's argument is compiled with the check off; real code then shares the
instantiation.
- `p4/t02`: real `cl(long)` returns 100, ghost `cl(int)` returns 1, `template <class T> constexpr int t(T x) { return cl(x); }`,
  `[[edg::r_ghost(constexpr int gw = t(1))]];`, real `constexpr int r = t(1); static_assert(r == 1);`: rc 0. Erased program: `r == 100`.
  Control `t03` (real use first): the error. Same: `t06` (class template static member), `t08` (variable template), `t11`, `t12` (ADL),
  `p7/w10` (ghost statement in a block), `w11` (in a lemma body), `w12` (in `[[edg::r_pre(...)]]`, an ordinary registered attribute).
- Void lemmas only: `p7/w14` + `gen/w14_lemma_overload_real_void.int.c`: real `void h(long) { hits++; }`, lemma `void h(int)`, real
  `template <class T> auto t(T x) { h(x); return 0; }` first instantiated in a lemma body; rc 0; the generated `t<int>` calls the omitted
  ghost `h` (`{ h(__5_29_x); return 0; }`), the erased program calls `h(long)`. Also `gen/g1.int.c`.
- Held: a single non-overloaded ghost name is bound at the template's definition and refused there (n07, n33, w13); a plain template
  instantiated at the end of the unit is refused (`gen/g2.cpp` with `--instantiate=used`).
- Reach: `cerastes verify` refuses every user template ("a template is not supported", decision 0012) [R: `gen/ct.cpp`]: fail closed
  today, live the day templates are admitted. Fix: save and zero the depth around every instantiation; tests.

**B3. Two implicit references never reach the checked node builders in the front end proper.** [R]
- (a) `__attribute__((cleanup(lem)))` on a real variable with `lem` a lemma: rc 0 in C23 and C++20 (`p3/n51`, `n26`);
  `gen/g4.int.c` emits `int x __attribute__((cleanup(lem))) = 0;` with `lem` omitted. cerastes refuses `cleanup`
  (`unsupported_attribute`, decision 0011 item 7) [R: `gen/cu.c`].
- (b) A placement `new` that overload resolution gives to a ghost `operator new`: rc 0 with the front end alone (`p4/o03`, and
  `gen/g3.cpp --no_code_gen`, with a real `operator new(unsigned long, long)` that the erased program would call). The error appears
  only when the IL is lowered (`cpfe` with code generation). cerastes is built with `DO_IL_LOWERING=0`
  (`cmake/EdgFrontEnd.cmake:52`), so it gets none; it refuses `enk_new_delete` (decision 0012) [R: `gen/cn.cpp`].
- Consequence for the evidence: the harness runs the series' `fn` tests with code generation. I reran all 162 error cases with
  `--no_code_gen`: every one rc 2 (`series/nocodegen.out`), so no recorded error of the series depends on lowering [R].

**B4. Ghost code can declare a TYPE that real code then sees; nothing marks or refuses it.** [R]
An elaborated-type-specifier of an undeclared tag inside spec-only code declares the tag in the enclosing real scope:
- a lemma's parameter in C++ (`p4/y02`: `[[edg::r_ghost(void lem(struct T *q) { })]];` then `namespace N { struct T *p; struct T { int a; };
  static_assert(!same<decltype(p), T*>); }`: rc 0; in the erased program `p` is `N::T*`). In C the parameter's tag does not leak (`y07`).
- a file-scope ghost initializer (`y04` C++, `y06` C23: `_Generic(p, struct T *: 1, default: 2) == 2`, erased 1);
- a ghost expression statement in a block (`p8/h06` C++, `p8/h05` C23 rerun with `--c23`: rc 0); a lemma call's argument (`h07`).
- Refused: the declaration-specifier form `struct T *g = 0` (n39, n43 to n45, y03, y05), definitions in expressions (y08 to y11), a
  lemma's return type (y13).
- Reach: the lemma parameter is a cerastes shape (item 16: pointers; structs of the verified files). Whether a silent behavioural
  difference can be built inside cerastes's subset (it needs an overload, `_Generic`, or a conversion that tells `::T*` from `N::T*`) is
  **not determined**; settle with the EDG refusal (a tag declared while `in_spec_only_code()` outside a spec-only function's body) or a
  Part E rule (every type named in ghost code is declared before it) with a must-fail test.

**B5. A set of ghost overloads hides real functions silently where failure is not an error.** [R]
`p8/h01`: two lemmas `N::h(Tag)`, `N::h(Tag2)` hide `::h(long)`; real `template <class T> concept C = requires(T t) { h(t); };`
`static_assert(!C<long>)`: rc 0 (erased: true). `h03`: the same through SFINAE (2, erased 1). No ghost is selected, so no name error. A
single ghost name is refused at the template's definition (h04). Reach: templates refused today [R]; overloaded lemmas refused by item
16's text [I].

**B6. Constant evaluation executes ghost statements.** [R]
`p6/c01`: `constexpr int cf(int x) { [[edg::r_ghost(x = 5)]]; return x; } static_assert(cf(1) == 5);` rc 0. `c03`: a ghost call of a
(non-constexpr) lemma inside a constexpr function makes a real requires-expression false (rc 0; erased: true); `c06`: `int r3 = cf2(1);`
silently becomes dynamic initialization. Reach: "a constexpr function is not supported" [R: `gen/cc.cpp`]. Fix: the evaluator skips
`statement_is_spec_only` statements, or spec-only code is refused in constexpr/consteval functions.

## Should fix

- **S1. Statement expressions are accepted in ghost code (C and C++)**, with a `return` of the real function (`p5/u10`), a `goto` to a
  real label (`u09`), a `static` local (C, `u13`: (viii) bypassed), types (`u14`): all rc 0 [R]. The top-level forms are refused (p1/s15,
  s16). Generators keep the real code after it (`gen/r2.int.c`). The briefing lists `({ })` as refused. Either EDG refuses it, or Part
  E's reader refuses `enk_statement` (as `annotation_checks.cpp:924` does for annotations) with a must-fail test.
- **S2. `throw` as a ghost expression (`p5/u12`, p1/s16 line 4) and a ghost call of a `_Noreturn` lemma (`u11`) are accepted**; EDG's flow
  analysis then calls the real code after it unreachable. Part E must refuse both; must-fail tests.
- **S3. A linkage specification without braces is accepted** (`extern "C" void cg(void) { }`, `extern "C" int cv = 0`: p1/s08, p5/u07;
  marked and refused in real code). Item 14 (i) lists it as an error; the braced form is one. Refuse, or correct the rule text.
- **S4. After a label is accepted** (`L: [[..]];`, `case 1: [[..]];`, `default: [[..]];`: `p5/q06` C23, `q07` C++; rc 0), against
  attack 2's list. Harmless for erasure, but with commit 5 (`statements.c:1011`, `:6170`: no jump diagnostic for a spec-only variable) a
  real `goto` or `switch` skips a ghost local's initializer in C++ too (`q11`, `q12`: a warning only). The encoder must not assume a
  ghost local is initialized on every path: must-fail test (a jump past the initializer, then a `check` of its value).
- **S5. False refusal:** a ghost statement in a block that instantiates a constexpr or deduced-return function template gets "spec-only
  code must be a declaration of variables..." (`p3/n32`, `p4/t04`): the counter at `statements.c:1611-1620` counts the instantiated
  body's statements. Fail closed; same repair as B2.
- **S6. Tests missing in the series (invariant 2)** for every shape of B1 to B6 and S1 to S4; and the names tests should also run
  without lowering (B3b).
- **Recommended for Part E's sweep (closes B1, B2, B3 and B5 on the cerastes side whatever the fork does):** refuse any IL reference to
  a spec-only routine or variable (expression nodes, new/delete routines, attribute arguments) from a statement that is not marked and
  not inside a spec-only routine; refuse a spec-only routine or variable that an unmarked statement references; refuse ghost
  attributes in a constexpr/consteval function. Item 18's text describes only the marked side.

## The attacks

1. **Shapes: held except B1, S1, S3 (and S2).** Refused [R: p1]: alias and typedef (s02, s03), type and enum definitions and forward
   declarations (s05), `static_assert` (s06), namespace and alias (s07), braced linkage specification (s08), `asm` (s09), a lambda
   (s10), a macro giving `;` or a second statement, two declarations, two definitions (s13, s14), a label, `return`, `goto`, `break`,
   `while`, `{}`, `;`, `case`, `try`, `for`, `switch`, `co_return` (s15, s16), a function declaration, a template, a structured binding,
   `friend`, `export`, a concept (s17), a VLA (s19). Accepted beyond the plain shapes (Part E must gate): `= delete`, `static`,
   `inline`, `constexpr`, `consteval`, a trailing return type, `noexcept`, default arguments, variadic, a function-try-block, arrays,
   references, `volatile`, `auto` (p1/s18), tentative definitions, `x++` on a real parameter (s19), a ghost `main` (p4/o14).
2. **Placement: held except S4.** Errors [R]: member (q01, q02), parameter (q03), condition and `switch` init (q04), `for` init (q05),
   every unbraced body including `do` and `switch` (q08), on a declaration, a statement, a block, a class, an enum, a namespace, an
   alias (q09), 21 more positions in C++ and 10 in C (`p9/d01`, `d02`: none dropped silently). Accepted: nested blocks, loops,
   try/catch, a lambda body, a local class's member function, a member function body, constexpr/consteval bodies (`p5/q10`). Parsed
   once at the tokens' own positions: `decl_position` 4/22 for `g` in `gen/m1.il`; each error is reported once.
3. **Names: held wherever the name resolves directly; broken by B2, B3, B5 (and B1).** Errors [R: p3, p4]: `typeid`, `alignof`,
   `typeof`, `decltype` of a lemma, a requires-expression (plain and in a concept), SFINAE with a winning ghost overload (n09 to n12: a
   hard error, not a silent failure), a block `extern` (n19, n48) and the reverse (n20, n49, n50), `friend` (n17, n18),
   using-declaration, using-directive, qualified names (n21 to n23), reference, pointer and function template arguments (n24),
   constexpr/consteval bodies, `__builtin_*`, an enumerator initializer, a macro, default template and function arguments, NSDMI and
   bit-field width, a noexcept-specification, `enable_if`, an `asm` operand, `_Generic` and the C forms (n46, n52), the operators
   `+`, `==` rewritten, `<=>`, comma, a literal operator, range-`for` `begin`/`end` by ADL (o01 to o08), a defaulted `operator==`
   (`gen/g6.cpp`). Shadowing: real code sees the ghost and is refused (n13, n14).
4. **Marks, templates, generators.** Marks [R: `gen/m1.il`, `--no_il_lowering --il_display`]: the routine `lem`, the variables `g` and
   `h`, both `stmk_expr`; `stmk_decl` and `stmk_init` unmarked. Template contexts refused: generic lambda, lambda and local class in a
   template, nested class of a class template, a friend defined in one, an abbreviated template (p7/w01 to w05, w08); an explicit
   specialization's body is accepted (w06: not a template). Generators: no ghost declaration, initialization or call where the ghost
   statements stand (`gen/k01*`, `k03*`, `k06*`, `g5.int.c`), but see B1 (real entities erased), B2 (a real instantiation calls the
   ghost) and B3a. **Rulings on the residues:** ordinary routines that ghost code references, emitted by the C generator (k01: the
   constructors and the vtable, never called): behaviour-neutral. The EH frame for a reference ghost local or a temporary whose class
   has a destructor (k03: pushed and popped, no cleanup entry, no destructor call; the C++ generator's output is clean):
   behaviour-neutral; refusing those shapes would make (vii) uniform (`attribute.c:2991-3007` tests only the variable's own type), and
   item 15 refuses the types anyway [I]. The C++ generator writing a registered attribute's argument that names an omitted entity (and
   a ghost `using`, B1): the output does not compile; a limitation, not a change of behaviour. New: the static locals of a lemma's body
   are emitted as dead data (`k06`: `_ZZ3lemiE1s`, `_ZZ3lemiE1t`) and are not marked: neutral; Part E reaches them only through the
   lemma's body.
5. **(vii) and (viii): held.** [R] Constructors with effects, a polymorphic class, arrays of classes, a reference to a class: accepted,
   and nothing of them is in either generator's output (`gen/k01*`: `f` is `return counter;`). Refused: a member, a base or a virtual
   destructor, arrays of them in one and two dimensions, at block and file scope (`p6/k02`, 7 errors). Block-scope `static` (constant
   and dynamic), `thread_local`, `extern`, `static const`, `static constexpr`, `constinit static`, C's forms: all refused (`k04`,
   `k05`). File-scope `static`, `extern`, `thread_local`, `inline`, a reference to a temporary, with dynamic initializers: accepted,
   omitted with their initializers by both generators (`k06`); unnameable by real code: safe for the mechanism. A `static` local in a
   lemma's body: right as far as I can see (the body is ordinary IL, nothing in it is skipped) [I]; I did not rerun the detector.
6. **Nothing else parses this way: held.** [R: `p5/a01` to `a04`] `gnu::unused(int a = 0)`, `clang::annotate`, an unknown namespace,
   `edg::r_gost`, `edg::ghost`, bare `r_ghost`, `__attribute__((r_ghost(...)))`, `edg::r_pre(int g = 0)`: errors or unknown-attribute
   warnings, and none of the names is declared. `[[using edg: r_ghost(...)]]` is the attribute and behaves as it.
7. **The lane's list:** a lambda in ghost code refused; lemma forms and statement expressions as above; `pending_spec_only_args` and
   the fuzz not examined.

## Notes

- Ghost code that writes real state is accepted by EDG by design (`x = 1`, `x++`, `sizeof(int[x++])`, a ghost local with
  `cleanup(real_fn)`, whose call the generators omit: `gen/g5.int.c`). Item 15 is the only gate; Part E should refuse any attribute
  inside a ghost declaration.
- In C99 mode `[[...]]` is accepted and a function implicitly declared by ghost code is visible to real code (`p3/n47`); same meaning.
- `#pragma weak real = lem` and `alias("clem")` are accepted (`p4/o11`, `p3/n31`): strings, the same in the erased program.
- The merge `53fc340af0`: parents `92cf5497f3` and `a338c80771`; the added and removed `src` lines of its first-parent diff equal the
  series' exactly; the clone is on `219`, clean [R].

## Reproduced, and not

Reproduced: every error case of the series' tests with the front end alone (162, rc 2) and its accepting tests (33 cases, rc 0)
(`series/*.out`); the marks; the tokens' positions; the generators' omissions; the class and storage rules; the merge's content; cerastes's
four refusals (`build/cerastes verify`, main build). Not reproduced (not attempted, local round): the `.rto` recordings and the two
64-bit suites on the box, F4 (cerastes against the series and the pin), the freed-memory detector runs, the IL dump through the probe
registration, the fuzz. Not determined: B1 and B4's reach through Part E (unwritten); whether `cerastes verify` would see a folded
constant for `sizeof(struct T *)` in a ghost expression.

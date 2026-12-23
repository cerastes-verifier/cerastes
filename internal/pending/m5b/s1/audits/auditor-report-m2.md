# Audit M2 (M5b session 1): the merge of upstream 5f9fcbce53 into the fork (merge commit 81af5f444b)

Auditor: soundness-auditor. 2026-12-23, 03:57Z to 04:29Z (time box 90 minutes; stopped when the three questions were answered).
Marks: [R] run or read in this session, [I] inferred. Nothing was written in any repository; no process of mine is left.
Binaries: copies taken 03:57Z of `$S/m/stock/bin/cpfe` and `cpfe-cp` (the merge; sha256 of cpfe `b958065a...`; no source file of the
fork worktree is newer than the binary, and it holds both sides' symbols) and of `$S/m/base/bin/cpfe`, `cpfe-cp` (c7c4769bca;
`4bb4da63...`). **Every probe is on the STOCK build. cerastes's configuration was not built (the session's rule), so each
statement about cerastes is [I], from its sources.** "clang mode" = `--clang_version=210108` with `--c++20` or `--c23`.

## Verdict

**No blocking item.** The merge loses nothing of either side, changes the output of none of the fork's tests, and on every
path of the 50 commits that I read or probed the five rules fire as before, in cerastes's two modes. I found no construct
that upstream added since `ec2f12cffa` in which a contract, a ghost statement or a spec-only name is accepted in C++20 or C23
with no fork rule and no cerastes refusal (bounded by what is listed under "Not looked at"). There is no fix-up commit to audit.
One upstream change of the merge CLOSES a gap of rule 1 (item 9). Three should-fix items (1 to 3), none caused by the merge;
the rest are notes.

Decisions needed from the orchestrator: none that blocks. Three things to pass on: item 1 to lanes R and Q and the analysts
(probes of templates in clang mode on a stock build are vacuous without one option), item 2 to the notes ("Open audit findings"),
item 3 to T-U and Part E.

## Question 1: is every fork rule still reached? Yes, on what I checked

Reproduced [R]:
- `git show --remerge-diff 81af5f444b`: the two resolutions the merger describes and nothing else.
- No line lost, whole tree: the sorted added and removed lines of `diff 7d987c9fcd 5f9fcbce53` equal those of
  `diff c7c4769bca 81af5f444b` (md5 `254998f9...`), and `diff 7d987c9fcd c7c4769bca` equals `diff 5f9fcbce53 81af5f444b`
  (`f1757ddd...`); the two file lists are equal too.
- The merger's list of functions that both sides changed, recomputed my own way (`overlap.py`: line ranges of each side's diff
  against the merge, mapped to the closing comment): exactly `pointer_declarator`, `r_declarator` (declarator.c),
  `compound_statement_full`, `statement` (statements.c), `full_specialization` (templates.c), and adjacent declarations in three
  headers. Read in the merged tree: the fork's test `derived_type == NULL` stands at `function_lparen` (declarator.c 8461),
  upstream's wrapper replaces an already built reference type at 6200 and 8775 and only under `CREATE_LEXICAL_TYPEREFS`;
  upstream's hunk of `full_specialization` is inside the variable branch; in `statement` the fork's only change is the
  `tok_semicolon` case, which clears `p_start_pos` itself, and there is no early return before upstream's new clearing.
- Upstream's side read in full (`git diff 7d987c9fcd 5f9fcbce53`): interpret.c, statements.c, overload.c/.h, templates.c,
  decls.c/.h, decl_spec.c, declarator.c, disambig.c, expr.c, exprutil.c/.h, class_decl.c, cmd_line.c/.h, pragma.c, lexical.c,
  host_envir.h, il.c, il.h, il_def.h, walk_entry.h, symbol_tbl.c, types.c. interpret.c is storage-stack bookkeeping only: no
  call path and no attribute check is touched. Upstream adds no builder of a variable or routine expression node (grep of the
  whole diff), so `check_not_spec_only`'s five call sites (il.c 24879 to 24987) are not passed by a new one.
- Every `changes/GH-*` test (139 files), every case under every option set, cpfe `--no_code_gen`: **2069 runs, whole output
  and exit status identical on base and merge** (`out/ghdiff-default.txt`); identical again with `--clang_version=210108`
  added to every run (`out/ghdiff-clang.txt`). (My first run parsed `//options:` wrongly and compared 68 command-line errors
  with each other; found and rerun.)
- **The fork's must-fail suite in cerastes's modes:** all `fn` cases under every option set (1832 runs) with clang mode forced
  (C++: plus `--no_defer_parse_function_templates --instantiate=used`, see item 1): every one is refused; no run died on its
  command line (`out/fnclang2.txt`; the two "accepted" lines are `fp` cases of `GH-spec-only-empty-decl-c`, my runner's
  reading of `//options:;fp:;fn:;fp`).
- **The fork's must-pass cases in cerastes's modes:** all `fp` cases in the harness's pairing (229 runs): accepted as written;
  with clang mode and the same two options forced, 227 are accepted, one dies on an option conflict (`--strict`), and one is
  refused, rightly: `GH-postfunc-gnu` (a C-linkage function declared in two namespaces with two contracts), whose silence
  is the documented limit of pure GNU mode; in clang mode it is #3607 (`out/fpclang.txt`). So no valid test program is
  refused in cerastes's mode, and that limit is not cerastes's.
- The session's `tools/sft2.py` (as corrected at 03:46Z) on the merged build: every GH test passes except
  `GH-spec-only-empty-decl-c` (3 failures, the runner's: it passes the type suffix of `//options:;fp:;fn:;fp` to cpfe as a
  file name). No `fn` GH test is without a `match_regex`, so a command-line error cannot pass one.
- My new probe batches a1, b1, b2, b3 give the same verdicts with `--no_defer_parse_function_templates --instantiate=used`.
- What M1 found is settled [R `internal/notes/m5b.md` 241-259 and "Owed by the pin move" 3, `orchestrator-state.md`]: items 1
  to 3 and 6 have homes, item 2 was run at the pin (four forms refused), item 4 is owed item 3, item 5 was corrected.
- Audit M1's probes again, 207 cases, on base and merge, default and clang mode, without and with `--instantiate=used`
  (`out/matrix-m1*.txt`): the merge changes no exit status and no error number in either mode. Clang mode differs from the
  default only in that statement expressions exist there: M1's item 2 (r6 cases 2, 3, 5; r6b 1, 3, 4) is accepted in
  `--c++20` clang mode, as M1 found under `--g++`. Known, with a home.
- New probes in clang mode on the paths of the 50 commits, about 300 cases (`probes/a1,a2,a3,b1,b2,b3,b4,c1,d1,d2,e1,k1,p1,q1,q2,q3,q4`):
  - rule 1: `take({})`, `T{}`, value initialization (`cec8742746`), masked copy and move functions (`eba08b849a`),
    destructors that stack growth dropped (`6def11fe3b`): refused, controls accepted; the exception is item 2;
  - rule 2 and the spec-only forms: type-transform names as casts and declarations (`06d634f299`), subscripts of array
    prvalues (`dba3b930f3`), bindings by data members (`3071f65c42`: still the form error #3639 in ghost code), redeclaration
    through an inline namespace (`32f7fb11af`: #3640 and #3651), `__thread`, every cast spelling, after a diagnosed `break`
    or `continue` and behind `__extension__` (`0ab92500fd`, the conflict's place): the errors, 20 of 20; in C23 15 cases at
    the conflict's place, identical on base and merge (`c1.c`);
  - rules 3 and 4: must-match through an inline namespace, with a type-transform spelling, beside the variable path of
    `full_specialization`, with `f<int(Ts)...>` (`752842c70c`), with the changed value category; substitution errors with
    `__make_unsigned(T)`, `__remove_pointer(T*)` applied once (`95ef1c1b1e`), nested designators (`0e4552feea`), an alias
    pack (`c132a6f600`): #3607 and #1867 where they belong, controls accepted;
  - a registered attribute in 48 C++ and 30 C positions where it cannot apply (`q1.cpp`, `q3.c`; three probes of mine had
    the wrong syntax for a label and a using-declaration and were redone in `q4`): refused in clang mode by an attribute
    error (#1835, #1847, #1866, #1882, #1885, #3607) in all but one, where it is attached and effective (before a lambda's
    parameters, clang's C++23 form: `r_noconst` there refuses the evaluation, `r_stmt` and `r_ghost` are #1835); one
    internal error (item 4);
  - rule 5: both generators on the three `GH-spec-only-gen*` tests and on M1's `g1`, `g2`, `g4`, both modes: no spec-only name
    in any output; the generated text equals base's except the layout of one class template under cpfe-cp (item 8).

## Question 2: a construct accepted where nothing sees it? None found; one correction to T-U (item 3), one addition to the owed list (item 5)

Base against merge in clang mode (`d1.cpp`, `d2.cpp`, `p1.c`, `p1.cpp`) [R]: newly an error: `int **` to `const int **` (#144, #513,
#167), a `__thread` variable template instance with a dynamic initializer (#1418), a type of an inline namespace redeclared as
a variable (was an assertion). Newly accepted: type-transform builtins in more places (item 3), a structured binding when
`std::tuple_size<S>` has no `value`, `static thread_local` member templates, `cnt<int(Ts)...>()`, the trait of a masked copy
constructor. Unchanged: `template for` is an error in `--c++20` clang mode; `auto(x)` is an error there;
`__builtin_clear_padding` and `__builtin_zero_non_value_bits` are undefined identifiers there; F-D reproduces (the
`static_assert` of `d1` case 16 fails on base with "4 == 1" and passes on the merge); the pragmas of `p1` behave the same on
base and merge (F-A's `ivdep` silent, `optimize` #1675). No new statement kind and no new attribute position among the 50
commits (il_def.h's diff: typeref kinds at the end, one bit `is_auto_cast`). error_msg.txt: upstream's 50 commits add no
message, so no number moves at this merge (the spec-only messages are #3639 to #3651 on the merged build, as T-U says).
il_def.h of the merge differs from upstream's by `ak_registered` only.

## Question 3: the fix-ups

There is none: `git log c7c4769bca..cerastes-m5b --first-parent` is the merge alone (checked again at 04:20Z), the worktree is
clean. Nothing to audit until run M has run. For run M see item 8.

## Issues

### 1. should fix (this session's method; not the merge): on a stock build, clang and GNU modes do not scan a function template that is not instantiated

- [R] `--c++20 --clang_version=210108` (also `--g++`, `--gnu_version=150000`, `--clang`): `template<class T> void g() { int x = "s"; undeclared(); }`
  is accepted with no diagnostic (`e1.cpp` case 1); default mode gives #144 and #20. Cause [R source]: `cmd_line.c` 5880 to 5893
  sets `defer_function_prototype_instantiations` for GNU versions from 3.4 when `FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED`,
  which is 1 in stock cpfe (`--dump_configuration`; `host_envir.h` 787-797: TRUE when `DO_IL_LOWERING`).
- Consequence [R]: five must-fail cases of the fork pass silently when clang mode is forced on stock cpfe:
  `GH-reg-account` 4, `GH-reg-err-pack` 1 and 2, `GH-reg-err` 17, `GH-typedef-fn-err` 8 (`out/fnclang.txt`); so do ghost code
  in a template (#3642), a spec-only name in a template body (#3650) and `r_loop` on a non-loop (`e1` cases 4 to 9, 15).
  With `--no_defer_parse_function_templates` on cpfe, or on cpfe-cp (deferral 0), every one of them is the error.
- cerastes [I, from `cmake/EdgFrontEnd.cmake` 50-62 and `host_envir.h` 787-797]: `DO_IL_LOWERING=0` with
  `ALL_TEMPLATE_INFO_IN_IL=1` makes the deferral macro FALSE, and `DEFAULT_INSTANTIATION_MODE=tim_used`; il-inventory's G1
  check 2 (a never-instantiated template has a prototype with a full body) agrees. So cerastes is not affected. Not run.
- **What to do now:** tell lanes R and Q and the il-analysts that a clang-mode or GNU-mode probe or test of a function
  template on a stock cpfe needs `--no_defer_parse_function_templates` (and `--instantiate=used` for errors in instances;
  stock's default is `tim_none`), or cpfe-cp. Without it "no error" proves nothing, and an `-ok` companion with a
  `--clang_version` or `--gnu_version` option set over an uninstantiated template passes without scanning it. Lane R's
  subject (substitution errors, an uncalled generic lambda) is exactly there.

### 2. should fix (upstream's, older than the merge; rule 1 can be passed): a copy done by a constructor template is treated as a trivial copy

- [R] `probes/a2.cpp` cases 1, 2, 4 and `a1.cpp` case 7, base and merge alike:
  `template<typename T> struct B { int v = 1; constexpr B() = default; B(const B&) requires false = default;`
  `template<typename U> constexpr B(U&&) : v(7) {} };  struct D : B<int> {};`
  `constexpr int f() { D d; D e = d; return e.v; }`: the front end folds `f()` to **1** and says
  `__is_trivially_copyable(D)` and `__is_trivially_constructible(D, const D&)`; clang++-21 and g++-16 print **7 0 0**
  (`native/n1.cpp`). With `[[edg::r_noconst]]` on the constructor template the evaluation is accepted (`a1` case 7): the
  function that runs at run time is never called by the interpreter, so its attribute is never asked. A direct copy of
  `B<int>` is right and refused (`a2` case 3). The IL is wrong at run time too: the generated C of
  `int g() { D d; D e = d; return e.v; }` copies bitwise (`__60_18_e = __60_13_d`) and returns 1 (`a2` case 6).
- Not from the merge: base behaves the same. `eba08b849a` (in this merge) reworked this very code and its first hunk
  (class_decl.c 22776) names the case, but this shape is still wrong. Not checked on unmodified upstream (no binary here);
  the fork changes none of the functions of class_decl.c that upstream's commit changed, and not types.c [R `overlap.py`].
- cerastes [I, `encode.cpp` 43422-43429, not run]: a class template instance and a struct with a base class are refused (M5,
  M7), so the class cannot be verified code today. A trait or a constant that only NAMES such a class is folded by the front
  end; whether that is refused is the same open point as T-U's row for `eba08b849a` ("if the class is accepted").
- Home wanted: "Open audit findings" (M8's list of EDG differences; an `internal/edg_bugs` entry once reproduced on upstream
  main; before M5/M7 accept such classes). No must-fail test exists.

### 3. should fix (T-U and Part E): `06d634f299` is not only a template matter

- T-U lists it in the templates row ("M5 territory", "no new position"). [R] `d2.cpp`: in cerastes's mode, without any
  template, the merge newly accepts `__remove_pointer(int*) x = 0;` as a block statement, as the first parameter
  (`int f(__remove_pointer(int*) x)`), as a functional cast (`__remove_pointer(int*)(3)`) and as a `sizeof` operand; base
  refused these (#254, #20) and accepted the same types at file scope, in a typedef, a later parameter and a member.
- The fork's rules see them (`b1` cases 1 to 4, `b3` cases 4 to 7). cerastes reads types through `skip_typerefs`, which gives the
  transformed type [I]; no cerastes test has such a type. Part E owes a verdict for each of the four forms.
- One difference from clang inside it [R]: `int f(int n) { __remove_extent(int[n++]) x = 0; return n + x; }`: the front end
  (clang mode) evaluates `n++` (generated C: `__T1 = (n++)`), g++-16 too (11), clang++-21 does not (10). The IL has
  `stmk_set_vla_size` and `stmk_vla_decl`, which the encoder refuses ("a variable length array", `encode.cpp` 40723) [I, not
  run]: fail closed. Worth one must-fail test at the pin move.

### 4. note (fork, fail closed, older than the merge): an internal error for a contract behind old-style parameter declarations

`int f(x) int x; [[edg::r_pre(x > 0)]] { return x; }` (`q3.c` case 23; `--c17` and `--c23`, both modes, base and merge):
`internal error #2656: assertion failed: conv_glvalue_expr_to_prvalue: bad expr (exprutil.c, line 23136)`, exit 134; the
expression printed is `param_ref: this`. The form `int f(x) [[...]] int x; { }` is a plain error. `GH-postfunc-err-knr` does
not have this placement. cerastes: the front end stops, so nothing is verified; the user sees an internal error at the line.

### 5. note: F-A's tests should have both orders

`[[edg::r_loop(n > 0)]]` then `#pragma GCC ivdep` (or `unroll`) then the loop is accepted with NO warning in C and C++
(`b2` case 16, `c1.c` case 12); pragma, then attribute, then loop gives #607 (`b2` case 17), as F-A says. A native build has the
pragma before the loop in both. The textual refusal that "Owed by the pin move" item 1 plans covers both; its list of
must-fail tests names only one order: add "annotation, pragma, loop".

### 6. notes: known families met again, unchanged by the merge [R]

- `[[edg::r_ghost(int g = 2 _Pragma("pack(1)"))]];` is accepted (`k1` case 18, C and C++): Part P's subject, cerastes's `pp_scan`.
- `int al(void) __attribute__((alias("lem")));` with `lem` a lemma is accepted (`k1` case 10): a name in a string; a native
  build has no `lem` and fails to link or compile.
- `#pragma STDC FP_CONTRACT`, `FENV_ACCESS`, `GCC target`, `push_options`, `novector`, `pack`, `weak`, `redefine_extname` are
  silent, and #607, #1039 and #2320 are warnings (`p1`): the same on base. Not chased (older than the range).
- A structured binding has no cerastes test at all (`grep` of `tests/`), so what the encoder does with one, by data members or
  otherwise, is not pinned. Not determined; one cerastes run of `struct S { int a; int b; }; int f(S s) { auto [a, b] = s; return a + b; }` settles it.

### 7. note: what the stock probes cannot show

Stock cpfe differs from cerastes's front end in `DO_IL_LOWERING`, `ALL_TEMPLATE_INFO_IN_IL`, the instantiation mode, the
source sequence lists and the macro records. Item 1 is one place where that changed an answer. Part E's build is the first
place where the rules run in cerastes's own configuration on this merge.

### 8. note for run M (question 3's only material)

cpfe-cp writes the class template of `GH-spec-only-gen-class` in another layout on the merge than on base (`template< class T>`
on one line against one token per position; 18 diff lines, formatting only; no spec-only name in either). The test is `rp`
(the program is built and run), so it should still pass; the commit is one of `97871b1ae8`, `9677c87d32`, `c132a6f600` (the
three that touch cp_gen_be.c; not bisected). The generated programs were not compiled or run by me.

### 9. good news, for the notes: the merge closes a gap of rule 1 that the fork (and the pin) has today

[R] `probes/a3.cpp`, clang mode, `--no_defer_parse_function_templates --instantiate=used`: a temporary whose destructor has the
no-constant-evaluation attribute, created before the constexpr storage stack grows (the shape of upstream's
`gh-656-constexpr-stack-growth`): base ACCEPTS the evaluation (case 2: the destructor call was dropped, so the attribute was
never asked) and crashes on case 4 (exit 139); the merge refuses both (#28 with note #3615). `6def11fe3b` is the cause. The
merger's sentence "more refusals, not fewer" is right, and this is a must-fail test the fork can add (none has this shape).

## Claims of the merger and the analysts: reproduced, and not

Reproduced [R]: the two resolutions; "nothing else in the remerge diff"; the list of functions both sides changed; GH tests
identical on base and merge (cpfe; with and without clang mode); `CREATE_LEXICAL_TYPEREFS` is 0 in stock cpfe and 1 in cpfe-cp
(`--dump_configuration`), and neither it nor `RECORD_FORM_OF_NAME_REFERENCE` is set in the stock `cmake_defines.h` or in
cerastes's cmake file, so it is 0 for cerastes by the same derivation [I for the cerastes build]; changes.log has 87 lines,
upstream's 13 and the fork's 81 with 7 common, no duplicate key; F-D; `template for` an error in C++20; pragma.c's change is
under `EXPENSIVE_CHECKING` (which IS 1 in the stock build, so the sampled check runs there).
Not reproduced: the cpfe-cp half of the merger's 1976 runs; the "0 warnings" of the build log; run U; anything on the pin
`f6ef17b29e` or on unmodified upstream (no binaries used); any cerastes verdict.

## Not looked at

c_gen_be.c, cp_gen_be.c, lower_il.c, lower_init.c, il_to_str.c, types.h beyond a search for statement and variable walks and
the generator runs above; ifc_modules_write.c; upstream's tests and expectations; dev_tools (only `edgtest/filter/__init__.py`,
which both sides changed: independent); Microsoft mode; C++23 and C++26 modes beyond three lambda cases; modules, coroutines,
reflection; the 150 commits before `7d987c9fcd` beyond M1's probes in clang mode; M1's items 1 to 3 (as briefed).

## Evidence

`/tmp/claude-1000/s/398352668150/scratchpad/audit-m2/`: `probes/`, `out/` (the saved runs; the generator outputs and a few one-off runs were printed only and are reproducible
with the scripts), `native/` (n1, n2
with clang++-21 and g++-16), `diffs/` (each side's diff per file), `run.sh`, `matrix.sh`, `matrix-inst.sh`, `ghdiff.py`,
`fnclang.py`, `fnclang2.py`, `fpclang.py`, `overlap.py`.

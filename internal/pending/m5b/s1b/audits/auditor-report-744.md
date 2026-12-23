# Audit 744 (soundness-auditor), one round: fork branch `m5b-744`, `7ca74c058a..1c84f4d9fc` (4 commits) -- 2026-12-23 14:36Z to 14:57Z

## Verdict
**No blocking finding established.** Through `decl_typedef` (C23 and C++20, cerastes's modes and the plain ones) I found no
redeclared typedef whose contract behind a pointer, reference, array, parameter, result or member pointer is dropped or
replaced without error 3607: 153 programs of my own (306 runs in the language modes, each with the parent and the tip binary) and the lane's
142 table lines.  The series does what its table says.

**Two silent losses remain on paths beside the walk** (items 1 and 2).  Neither lets cerastes verify a wrong program
today, but only because cerastes refuses the construct, and I READ those two refusals in `m5b`'s tree, I did not RUN
them (no cerastes run in this audit; M4.7's tree not read).  Each becomes blocking the day cerastes accepts the
construct (1: templates, M5; 2: a C23 tag redefinition, M8).  Nothing in the fork's documentation names either.

Marks: [R] = I ran it in this audit; [read] = source read, not run.

## Issues

1. **should fix (blocking for M5: fail-closed today only by cerastes's refusal of templates)** -- a redeclared ALIAS
   TEMPLATE is not checked.  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-744/src/templates.c:34128-34154`
   (`check_alias_template_redecl`, called at 34957) compares the two prototype instantiations with `identical_types`
   only; `check_typedef_function_type_attributes` is not called; the first declaration's type is kept.
   [R] `template<class U> using A = int (*)(int); template<class U> using A = F *; A<int> v1;` : rc 0, no diagnostic,
   parent and tip, `--c++20` with clang 21 emulation, plain, `-A`, `--c++17`; `--il_display`: `A<int>` is
   `int (*)(int)`; the other order gives `F *` (files `at1.bin-new.il`, `at2.bin-new.il` in the audit directory).  Same for a namespace opened
   again, class scope, three declarations, `F *` against `G *` (two contracts), `int(int)` against `F`, and a dependent
   form `U (*)(F *)` against `U (*)(int (*)(int))` (cases `at_*` of `c4.txt`).  [R] g++ 15.2 and clang++ 21.1.8 both
   accept an alias template declared twice with one type, so this is a program users can write.
   cerastes: [read] `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/src/backend/encode.cpp:44389-44400`
   rejects every canonical template declared in a verified file ("a template"); a template in a system file is skipped
   there.  Not run.  Fix in the fork: call the check from `check_alias_template_redecl` (same error), or at least name
   the case in `ext_intf.rst` and §5.17, and record it beside row 21 for M5.

2. **should fix** -- a C23 tag redefinition (N3037) drops a member's contract, with or without a typedef.
   [R] `typedef struct S { int (*f)(int); } T; typedef struct S { F *f; } T;` : rc 0, silent, parent and tip, `--c23`
   (both orders; also `struct S {..}; struct S {..};` then `typedef struct S *T;` twice; a union; a block-scope
   `struct S { F *f; }` after a file-scope one; a structure in a parameter list: cases `c23_*` of `c2.txt`, `c7.txt`).
   C17 and C++ give errors already.  [R] `--il_display` (`sr1.il`): two `struct S` entries, the second with
   `is_tag_redefinition: TRUE`; the typedef and every later `struct S` name the FIRST entry
   (`.../m5b-fork-744/src/decl_spec.c:5150-5187`: `class_type = prev_class_type`), so the walk leaves at
   `.../m5b-fork-744/src/attribute.c:5134-5135` ("One type entry: there is no difference below it"), which is not true
   here.  EDG's own comparison of the two definitions sees `long (*)(int)` against `F *` (error, [R]) but not the lists.
   cerastes: [read] `.../m5b/src/backend/encode.cpp:44354-44366` refuses a second definition of a file-scope struct
   tag; `encode.cpp:43403` a struct defined in a block; decision 0043 item 2 a parameter-list structure and a union.
   Not run, and I found NO test of the first: no `.c` file under `.../m5b/tests` defines one struct tag twice at
   file scope (search of every `tests/**/*.c`, comment lines removed, `^(typedef )?struct NAME {` at line start), and no
   test text has "N3037" or "second definition of the struct tag".  Wanted: that test (a member `F *f` against
   `int (*f)(int)`), and the case named in the fork's documentation, since the series says "every function type inside
   its type" and "not the members of classes" without it.

3. **should fix (documentation, 4 places)** -- the text claims more than the code does, and the list of what is not
   checked leaves out items 1 and 2: `.../m5b-fork-744/doc/source/ext_intf.rst:5341-5344` (the list has only the lookup
   merges and the template-ids); `.../m5b-fork-744/src/attribute.h:422-430` ("every function type inside its type");
   `.../m5b-fork-744/src/pending_changes/gh-typedef-ptr-redecl.txt`; and
   `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/744/upstream-section.md` ("for every
   redeclaration with the same type, alias-declarations included": an alias template's is not).

4. **note** -- P2's rule ("cannot be walked in parallel: the error if either reaches a flagged list", "including one in
   a template argument": commit `40683ddb78`, `ext_intf.rst:5334-5336`) does not hold for two dependent types of kind
   `tk_template_param`: `.../m5b-fork-744/src/attribute.c:5215-5218` (`default:`) accepts them.  [R] silent at the tip:
   `typedef TT<F *> T; typedef TT<int (*)(int)> T;` (template template parameter), `typename U::template X<F *>`
   against `X<int (*)(int)>`, `typename S<U>::template X<F *>::type` (cases `tp_ttp`, `tp_member_args`,
   `tp_member_nested` of `c4.txt`).  It is the known class (a contract in a template argument; cerastes refuses
   templates).  Not determined: whether each pair is one type entry or two (the result is the same).

5. **not determined (cerastes's reader, M4.7; what would settle it: one cerastes test)** -- the walk counts a routine
   entry that carries the list as "has the contract" also when no typedef is on the way.  [R] silent at the tip:
   `extern int (*v)(int); extern F *v; typedef typeof(v) T; typedef F *T;` (`comp2.c`; the composite is the later
   declaration's, `comp1.c` to `comp4.c`), `F f1; typedef F *T; typedef decltype(&f1) T;`, `typedef F NF
   __attribute__((const)); typedef F *T; typedef NF *T;`.  Sound if cerastes reads the list on such an entry (or
   refuses it), as §5.16 asks of a reader; if it read "no contract" there, the first program would be the 744 loss again.

6. **note (tests)** -- no test of the `tk_error` exit (`attribute.c:5136`) nor of class against struct (the lane says
   so); each error test's `match_regex` is one alternation over every case's line and pins neither the note nor the
   count of errors (the `.rto` recordings do, under EDG's harness, which did not run here).  The table's rows are each
   tested in one order only, except the pointer (the code is symmetric).  P3's cases 1 and 5 are refusals a single
   declarator gets too; cases 2, 3 and 6 are the ones about the list.

7. **note (a program without a flagged attribute)** -- same results everywhere I looked (see "reproduced"); in time,
   the walk repeats EDG's own exponential `identical_types` on a doubly branching chain of distinct typedefs:
   depth 24: parent 2.5 s, tip 3.5 s (`exp24.c`, `.cpp`); depth 20: 0.17 s against 0.24 s.

8. **note (over-refusals, all fail-closed)** -- `x > 0` against `x > 0L` for a `long x` is a mismatch (the equivalence
   is the expression tree's: §5.16's comparison, `bind_paramtype.c`); `fn<F>::ptr` (a function type rebuilt by
   deduction) against `F *` is a mismatch, rightly (the rebuilt type has no list); `typedef U T; typedef F *T;` errs at
   the definition (the lane reported it).  Two spellings of one type that I tried are accepted: `typeof(F) *`,
   `typeof(*(T)0) *`, `typeof(F *)`, `add_ptr_t<F>`, `rem_ref<F &>::type *`, `decltype(*T())` against `F &`, another
   parameter name, another result name.

9. **note (the pin's move)** -- `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES` exists (`attribute.h:430`); nothing tests it
   yet, so a cerastes built on an older fork would lack the check without a word (the lane's report 2 says the same).

## Reproduced [R]
- Binaries: `parent-bin` has no `typedef_function_types_differ`, `c1-bin` has it without `unmatched_types_differ`,
  `stock/bin` has both (`nm`); `stock/bin` is newer than the last change of `src/attribute.c`; the worktree is clean.
- "Fails on its parent", two proofs: P1's 49 error cases (20 C23, 29 C++20) all rc 0 on the parent, all pass at the
  tip; P2's and P4's 10 dependent cases all rc 0 on `c1-bin` (= `dff5527ddb`), all pass at the tip; the `-ok` files
  pass on all three.  P3's files pass on parent and tip (tests of what holds).
- All 24 `GH-typedef*` files: 0 failures at the tip; the 10 new files also with `cpfe-cp`; the `-ok` files with code
  generation.
- The lane's table probes (`744/probe/run.py`): my parent and tip runs are identical to `parent.txt` and `final.txt`
  (142 lines each); silent at the tip are exactly the rows the table calls silent.
- Differential, parent against tip, `744/diffrun.py`: 12209 files, 14556 cases; differences only in the 59 new error
  cases and in `SemaCXX/coroutines.sft.cpp` and `coroutines-exp-namespace.sft.cpp`, which crash with BOTH binaries
  (6 runs each: segfault or assertion at random, at a `co_await`).  The lane named one of the two files.
- 143 `GH-*` files naming `r_` attributes: same summaries, parent and tip (`GH-spec-only-empty-decl-c` fails 3 cases
  under this runner with both).
- Attacks that the tip refuses and the parent accepted (C23 and C++20): `_Atomic` (both spellings), `typeof` of a type
  and of an expression, `typeof_unqual`, `decltype` of a variable, a call and a function, `restrict`, a `const` array
  through a typedef (also as a parameter), `[static 2]` and VLA parameters, a function parameter adjusted, variadic,
  `_Complex` and `_BitInt` neighbours, arrays of arrays, three levels of nesting, `aligned`, `may_alias`, `noreturn`,
  `[[maybe_unused]]`, `__extension__`, `extern "C"`, a namespace alias, inline and unnamed namespaces opened again,
  class scope (with `-A` too), a lambda body, `if`/`for` blocks, a using-declaration followed by two typedefs, three
  declarations (first/first/other and other orders), a list of declarators, a pack (`Us (*...p)(F *)`), a generic
  lambda and three function templates at instantiation (cerastes's mode), C17 with an old-style parameter beside it.
  Lists that read the same and bind differently are refused: another overload, another namespace's variable, swapped
  parameter positions, another order, another attribute kind, another use of the result name.
- Errors already, unchanged: a using-declaration in class scope then a typedef; C17 `int ()` against a prototype; a
  top-level qualifier on a parameter (`F *volatile f`: EDG calls it another type); vectors of pointers (not allowed).
- Hygiene: no `cerastes` string in the diff, no trailer in the four messages, `il_def.h` untouched.

## Not reproduced / not looked at
- cerastes itself: nothing run (items 1, 2 and 5 rest on reading `m5b`'s tree); M4.7's tree not read.
- A precompiled header: tried, not examined (the stock build drops the PCH with "memory usage conflict" and compiles
  the header again).  IFC modules, several translation units, typedefs in spec-only (ghost) code: not looked at.
- EDG's harness (`edgy`, both configurations, the recordings), the gcc build: not run.
- Registered attributes without `RAF_TYPEDEF_FUNCTION_TYPE` on a redeclared typedef (markers): outside the question.
- Known, left alone as told: `S<F *>` / `S<int (*)(int)>`, the four lookup merges.

Files: `/tmp/claude-1000/s/398352668150/scratchpad/audit-744/` -- `run.py`, the case lists `c1.txt` to `c8.txt`
(programs written to `p/`), `at1..3.*.il`, `sr1.il`, `diffrun.mine.txt`, `lane-final.mine.txt`, `lane-parent.mine.txt`,
`r_parent.txt`, `r_new.txt`.  Nothing written in any repository; no process left running.

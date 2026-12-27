# Audit X, report 1 (Opus, 2026-12-26 22:30 to 22:55 New York): 0035 (rule K), 0037, 0038, 0039.  0036 does not exist yet: not audited
Read-only; probes, their outputs and scripts in `S/auditor-x/`.  Builds used: `up` = 6c9d69db9f, `m35` = the lane's build of 0035 (its `src/il.c` is byte-identical
to 53a6d891fb [run]), `pin` = 9a224d16f2.  No build holds 0037, 0038 or 0039: those three are read, with runs of the code they fall back to on `up` and `pin`.

**Verdict: approve all four commits.  No blocking finding.**  Five should-fix (F1 to F5), none a wrong value or a new bad pointer.

## 0035: what was asked
**(1) The five callers.** With t = the tree: before, t is mixed when it has a local node (function region, or a variable with `enclosing_routine`) and any
file-scope node, also below constants; now file-scope nodes below a *clean* file-scope constant do not count.  A clean subtree has no local node, so the
verdict changes for exactly one class: **t's root lies in a function's region and all its file-scope nodes are below clean constants** [read].
- `interpret.c` 36812 (36857 at the pin): that class; the expression is now recorded.  Right [run].
- `il.c` 5687: root in a function by its condition, so that class; the tree is referenced instead of copied.  The one risk is a reference in one function's scope
  to a node of another function's region (the copy went to the scope's own region).  Not seen: 0 in 188 displays, among them instantiations inside calls,
  generic lambdas, a local named from another function's template argument (`y1.cpp`, `x1.cpp`, `tmeml`).  A lambda's body shares the region of its enclosing function [run].
- `exprutil.c` 10172 (10182): after `do_fs_constant_fixup` a surviving expression has a file-scope root: no verdict changes.  The fixup's assertion reads roots only
  (`has_non_file_scope_ref`) and never calls the mixed test [read].
- `expr.c` 54525, 54535 (54758, 54768): the first has a file-scope root: unchanged.  At the second the copy's result was discarded already: the outcome is the same [read].
A2's report says the same; I agree with each line.
**(2) A function's node below the root of a file-scope constant's expression.** The new walk enters the expression and asks every node, so it finds one, also for a
constant whose expression was attached after it was allocated (`exprutil.c` 23078 ff.) [read].  Under gdb no probe has such a constant (41 programs, both
tools): the guard fired only for a variable node that names a *static* local, in 2 of them [run].  That half is a net that no test exercises.
**(3) What the stopped walk skips.** `ck_dynamic_init` in aggregates, template-parameter constants (with `expr_node_from_constant`, so through the scope's
reference), `ck_address` of a constant, `ck_init_repeat`, reflection: all are entered by the new walk as by the old one (`traverse_constant`, same flags) [read].
Skipped by both: a scope reference on a constant that is not a template-parameter constant; a variable reached by a `ck_address`; the captures of a lambda (F1).
**(4) Dangling, or lost on write and read.** `cpfe` and `cpfe-cp` both write the IL file and read it back, and both record these expressions
(`IL_SHOULD_BE_WRITTEN_TO_FILE` 1, `RECORD_BACKING_EXPRS_WITH_IL_LOWERING` 1 in `cpfe`, `EXPENSIVE_CHECKING` 1) [run].  Matrix: 21 operands x 28 positions, plain, in a function template
and in a member of a class template, plus x1, y1, C, libc++: no internal error that `up` has not; no reference to an entry that is not in the IL; the display's own marker
`**NON FILE SCOPE PTR**` appears only in F1's form, equally often in `up` and `m35`; the C++ that m35 generates prints, compiled with g++, the values of the original for every
matrix file that g++ takes [run].  A file-scope constant can be an orphan and is written with its expression (`il.c` 4962, `walk_entry.h` 716) [read]: the commit's "an entry of its own" holds.
**(5) A template argument that names a `static constexpr` local.** `template<const int& R> struct B { enum { e = R + 1 }; };  static constexpr int s = 3; constexpr int y = B<s>::e + 400;`:
dropped on `up`, kept on `m35`, IL clean.  `s` is reached through a `ck_address` constant, not a variable node, so neither walk counts it; harmless, `s` is an entry of file scope [run].  No test holds it (F2).
**Cost.** 2000 enumerators in a chain, a 60-level shared graph named 3000 times, an 800-step `constexpr` chain: no difference beyond the noise of ssh with `cpfe` [run; measured better in Re-read 1].  (`cpfe-cp` does not end on the
second within 2 minutes on unmodified upstream; not compared.)
**Reproduced of A2's claims:** the six expected lines of `GH-kept-expressions.sft.cpp` are absent on `up` and present on `m35`, both tools [run].  Not reproduced: the `changes` suite (no suite by my rules).

## Should fix
- **F1. `check_node_for_local_memory` (il.c 26491) does not see a lambda's captures.** `constexpr int k = 3; enum { L = [k] { return k * 2 + W; }() }; constexpr int x = L + 1;`: `x`'s
  expression was dropped and is now kept, though L's expression names the block-scope `k` [run, `m8/b2.cpp`].  The commit's comment and record 0084 K ("however deep it stands") say otherwise.
  The captures lie in the lambda's entry, not in the tree; `check_for_routine_scope_variable` in the same file handles them.  Not blocking: the bad pointer (the file-scope lambda
  entry to `k`) is upstream's and is there without K (see N1), the value is right, and L is judged by its own expression.  Fix: the same loop over `capture_list`, or say it in K.
- **F2. The tests hold only the half that changed.** Nothing pins "a tree that is mixed otherwise is treated as before", nor (5), which the advisor asked for as evidence.  Add to
  `GH-kept-expressions`: `B<s>::e + 400` (kept), and `static constexpr int s = 3; enum { L = s * 8 };` (still without an expression).  Taking the guard away would pass both new tests today [inferred].
- **F3. Ordinary forms that still lose the expression** (fail closed: C1 will refuse them; half B and the user docs should know) [run, both builds; cause seen under gdb for (a) and (b)]:
  (a) an enumerator (or anything else scanned in file scope) that names a *static* local: `static constexpr int s = 3; enum { L = s * 8 };`: L has no expression, so L and all that names it are refused.
  No memory rule needs this drop: `s` lies in file scope; the test asks `enclosing_routine != NULL`, not `!in_file_scope(variable)`.
  (b) a default member initializer that is an expression: `struct P { int a = 2 * 8; long b = 3; }; constexpr int x = P{.b = 2}.a + 1;` is the bare 17 (with `a = 16` it is kept): a constant of the
  function's region points straight at the member's file-scope expression.  Also a parameter's default in the same shape inside a cast's bound: `sizeof(((int (*)[g(P{}) + 5])0)[0][0])`.
  (c) a template argument in a `requires` expression: `requires { typename AA<W + 1>; }` (cause not looked for; not the mixed test's change).
- **F4. 0035 ran only `changes`.** `20f4cc541d` came from aborts in EDG's nightly tests, which it does not name.  Before the pin moves, the whole EDG suite in both 64-bit configurations.
- **F5. 0039 needs a test in the fork after the merge:** a registered (contract) attribute before `using enum` in a class.  By reading it is right: the fork's `disallow_attributes` (decls.c 658 at the pin)
  makes it an error and accounts for it, whatever severity the caller gives.  At the pin: namespace and block scope give "attribute does not apply to any entity"; class scope is the internal error [run].

## 0037 (read)
- Region of the copy: the action runs in file scope (region 1) for a declaration, a definition, a `static` one, an old-style definition and one after a struct definition; in the function's region only for a
  block-scope declaration, where the entry lay before too (bug 0040) [run under gdb on `up`].  So no new pointer into a function.
- An error on the first of three: issued once, the entry removed, later functions unmarked; only in a program with an error.  An error on the second leaves the first marked.  A member list
  `_Noreturn int a, b;` takes the same path.  The early return is reached only after an error; no valid path loses the mark or a diagnostic.
- The list is handed on elsewhere only by explicit specializations (`templates.c` 34852), C++ only: at worst a second position entry.
## 0038 (read)
- The row is `t|p|r|v|d`: type, parameter, routine, variable, field; `get_func_type_for_attr` has a case for each of the five.  A lambda is a routine.  The non-GNU forms on a non-routine stop at the first branch.
- The mark does not leak through a typedef: with `__attribute__((noreturn)) F *cb` a call through another `F*` still gives "missing return" [run on `up`, the same path].
## 0039 (read)
- No attribute appertains to something later there; g++ 15 rejects `__attribute__` before `using enum` too [run].  The class path takes up attributes only when they were put back (same flag), so the assertion holds.
- Outside Clang mode it now rejects what was silently accepted, as the bug file says.  A plain attribute stays absent from the IL, so 0074's rule still refuses it in cerastes [read].
Reproduced on `up`: the crashes of 0037, 0038 (the valid form) and 0039 (Clang mode); the silent drop at namespace scope [run].  0037, 0038, 0039 merge into F without a conflict [run].

## Notes
- N1. Beside it, on unmodified upstream: `int g() { constexpr int k = 3; enum { L = [k] { return k * 2; }() }; return L; }` is an internal error in `cpfe` and `cpfe-cp` (`mem_manage.c` 1982): a file-scope lambda
  entry points at the function's capture list.  `cerastes-fe` accepts it at the pin, with the bad pointer in its IL (memory that is not freed there) [run].  A bug file is the orchestrator's choice.
- N2. A constant can have both a direct expression and a scope reference (`int a[L + 1]`; 14 to 48 per matrix file, on `up` too): the two are copies of one expression.  Half B's reader of C1 (a) must accept both signs at once.
- N3. K makes one more kind of program reach bug 0041 in `cpfe-cp` (recorded as ABORT in `changes.log`): stated in the commit and the bug file; cerastes does not generate C++.

## Not reached
0036 (no commit); runs of 0037 to 0039 on a build of their own; `cerastes-fe` with K (no such build yet: repeat `mx/`, `y1.cpp` and `m8/b2.cpp` on it with the display's marker, `S/auditor-x/batch.sh` does the sending);
IL written for precompiled headers and modules; `--instantiate` options.

# Re-read 1 (Opus, 2026-12-26 23:24 to 23:34 New York): `git diff 53a6d891fb fe443d74f1`
**Verdict: approve fe443d74f1.**  No blocking finding, no should-fix.  My first round missed the abort: no probe of mine converted a class constant through a conversion function.
Builds: the lane's `m35` was rebuilt and its `il.c` is byte-identical to fe443d74f1; `m86`'s text of the three functions is identical to it; `m84` holds the first version [run].

**(1) A constant that is no IL entry behind a node of a function's region: none found, at any caller** [read, every site].
- A node or a dynamic initialization gets its constant at 39 assignments (lowering included) and through three makers.  `alloc_node_for_constant` always allocates.  `alloc_node_for_allocated_constant` and
  `set_dynamic_init_constant` get allocated constants at every caller (`alloc_*`, `move_local_constant_to_il`, `init_con` of an init state), but for the next two:
- `constant_conv_function_result` (exprutil.c 6772) is the only place that stores a stack constant.  Its node is made in file scope (the region is switched before the four allocations) and is not copied: the base-class
  casts wrap it (il.c 25166).  Such a tree has a file-scope root, so K has no say in it anyway.
- `make_glvalue_from_null_ptr_constant` (expr.c 33689) stores a `local_constant()`, which has a prefix and lies in file scope: no abort, the right answer, and no expression below it.  Three of its callers'
  functions assert or switch to file scope; `make_two_dummy_glvalues` may be called in a function's region.  The verdict there is upstream's.
- `gh-725`, `constexpr-switch2` (cpp0x; in `cpfe` too) and `attr-no-dangling9` abort on `m84` and are clean on `m35` and `m86`; a probe with conversion functions at every place a constant is asked for is clean [run].
**(2) Verdict-neutral: yes.**  A constant node in file scope sets "file scope seen" itself, so skipping its clean subtree never mattered: below it only a local node can change the verdict, and a clean constant has
none [read].  A file-scope constant below a node of a *function's* region is still skipped when clean, so K keeps its whole effect.  The C++ generated by 53a6d891fb and by `m86` is identical for the 21 matrix files
and x1, y1, p2, p3 [run].  Every positive line of the amended `GH-kept-expressions` matches on `m86` with `cpfe`; with `cpfe-cp` the "Untouched" line does not match on the source itself (that name has no
mangled form there); the recording's match comes from the harness's second pass over the generated C++, so the negative line is not vacuous [run; read in the recording].
**(3) F1's hunk.**  `check_for_routine_scope_variable` does not recurse: per node one kind test, for a lambda one pass over its capture list, never its body [read].
- F1's program is dropped again (`m8/b2.cpp`; under gdb the walk stops at the lambda, `var=k`) [run].
- No false "local": file-scope constants with lambdas without captures, with init-captures, a pack and nested lambdas keep their expressions; four programs under gdb show no other stop [run].  (`this` captured in
  a member initializer was only run, not below a constant.)  The
  union is read only for a plain capture, NULL is tested.  A captured variable of a lambda *inside a body* is not reached.
- It writes `last_routine_scope_variable_found`.  Its three readers (expr.c 54467, 54638; il.c 5672) read it straight after their own call, before any mixed test: not disturbed [read].
- Cost, user time of `cpfe` on the lane, up / fe443d74f1: a lambda with 40 captures below 400 enumerators and 2000 labels 0.38 / 0.38 s; 2000-step chain 1.1 / 1.2 s; 3000 references to a 60-level shared graph
  0.28 / 0.44 s [run].  The last is the new walk repeated per reference; bounded, no action.
**Notes.**  (a) The pointer into function memory of N1 appears equally often on `up` and `m86`.  (b) `enum { L0 = [] { return W + 7; }() }; case L0 + 500:` and `AA<L0 + 1>` stay bare numbers on all builds, and not
by the mixed test (gdb: never reported mixed): one more form for F3, cause not looked for.  (c) F4 stands: the six suites must be clean on a commit that holds fe443d74f1 (`six-f3` was running).

# 0036 (Opus, 2026-12-27 00:07 to 00:11 New York): `git show 9e8bb66e3a`
**Verdict: approve.**  No blocking finding in the commit.  Two should-fix, both beside it (F6, F7).  Builds: `m36`'s `interpret.c` is byte-identical to the commit [run].

**What it does.**  One line at the only host `memcmp` whose result becomes a value (`interpret.c` 13014; the other host comparisons in `interpret.c`, `exprutil.c`, `folding.c` test equality only)
[read].  It maps the sign and keeps zero, so the test for a read past the end (`equal_not_okay && ret_val == 0`) is not disturbed [read].  Element loop, same-pointer return and length 0 are untouched.
**Values**, 46 expressions, g++ 15.2 and clang 21 against `up` and `m36` in both modes [run].  Wherever a compiler gives a value for `memcmp`, `m36` gives the same, but for two rows whose fault the commit does not touch (unspecified bytes; `m3[0]`, below) and one
where it gives no constant (a member array read into the next member: g++ 0, clang refuses too).
- Bytes: unsigned, also from `signed char` against `unsigned char`; 0x80, 0xfe, 0xff on either side; `int`, `short`, `char16_t`, `wchar_t`, `bool`, `enum : unsigned char` objects by their target bytes; a partial `int`; offsets.
- Equal prefix 0; length 0 is 0; a length beyond the object: the sign if a difference comes first, no constant if not (g++ is stricter: with literals it takes no such length); length `(size_t)-1` the same.
- The same pointer twice: 0 in g++ mode for any length, as g++; in Clang mode with a length beyond the object no constant, as clang.
- Unspecified bytes: `char a[4]; a[0] = 1;` compared over 4 bytes gives a value (217 before, 1 now) where g++ and clang refuse the constant; `char a[4];` alone against zeros gives 1, g++ 0.  `targ_map`, which could
  tell, is never read.  On `up` too; needs a program that reads an indeterminate value.
- `m3[0]` against `m4[0]` over 4 bytes of a `char [2][2]`: -1, clang refuses, g++ 0.  On `up` too.
- C: `__builtin_memcmp` is no constant expression for the front end in C, before and after (gcc and clang take it): fail closed.
**Recordings.**  The seven files lose the errors at lines 101, 102, 112, 113, 151, 152, 154, 155, 157, 158, 173 and gain nothing; my run of case 1 gives the same difference [run].  Every `memcmp` line of the test without an
`expected-error` now passes, as in clang.  Line 173 (`kb000100.bb`, a `bool` array) is an `expected-error` line of clang's; the error went because the value is now right (g++ accepts it; line 172 passed before): not a loss.
The 32-bit recordings hold none of these errors.  `edg_x86_64` expects ABORT for this test on upstream, so only the other configurations exercise it.
The new test fails before (values -25 ...) and passes after [run on the same expressions].

- **F6 (should fix, not this commit): the element loop has the wrong sign for a negative `wchar_t`.**  It compares with `op_1_signed=FALSE` (`interpret.c` 12904).  `constexpr wchar_t a[] = {-1, 0}, b[] = {1, 0};`:
  `__builtin_wmemcmp`, `wcscmp`, `wcsncmp` give 1, clang -1; `std::wstring_view(a).compare(std::wstring_view(b))` is 1 for the pin's front end, -1 in g++ 15 and in clang with libc++ [run].  The imported test shows it
  too: line 346 is the one `memcmp`-family line that clang accepts and the recording rejects.  A wrong value of the same family as 0036: it needs a bug file of its own, and half B must not trust the value (a call seen is refused).
- **F7 (should fix, text): bug file 0036 says that GCC gives -1, 0 or 1 "for all of them".**  Not for `__builtin_strncmp`: g++ 15 and 16 give 254 for `("ab\xff", "ab\x01", 3)` and 25 for `("z", "a", 1)`; the front end
  and clang give 1 [run].  True for `memcmp` and `strcmp`, so the commit's own text holds.  For cerastes: only the sign of a constant `strncmp` may be relied on.

# edg-fork report 1 (session 2, step 1): the class-type refusal measured

2026-12-11 ~02:10 UTC. Claims: [R] = output I produced this session (file or command named), [I] = inferred.
Scratch: `build/m4.5f3/s2/edg-fork/s1/` (model class `seq.h`, programs `t1..t6.cpp`, outputs `o2..o6/`, `relax-experiment.txt`).
Fork worktree `m4.5f3-fork` stays at `142bd33bd4`, clean; nothing committed or pushed [R: `git status`].

## 1. Outcome

**Yes, the refusal fires, on every ghost local of `cerastes::seq<int>`, and a fix is needed for item 12** (the class has a
user-declared default constructor, so `is_trivial_class` is false). It fires at the declaration, at the ghost local's line, with the
error "variable "a" has a class type that is not trivial: a spec-only variable cannot have a constructor or a destructor"
(`ec_spec_only_class_type`: `statements.c:7913` in a block, `decls.c:21352` at file and namespace scope; the test is
`spec_only_variable_type_is_ok`, `attribute.c:2994` to `3004`) [R: `t1.cpp`, series' `cpfe --no_code_gen --c++20`, 5 errors for
lines 7 to 11]. **The lemma side needs nothing**: the lemma definition with parameters `seq<int> s` and `const seq<int>&`, and the calls
`lem(c, 3)`, `lem(seq<int>(1, 2), 3)`, `lem2(c)` produced no diagnostic [R: the same run, no error at lines 4, 5, 13 to 15]; the refusal tests
variables only. Side findings: section 4 (one crash of the series that must be fixed too) and section 5.

## 2. The model and the programs [R]

`s1/seq.h` is item 12's class in a scratch header: `seq()`; `template <class... U> requires (sizeof...(U) >= 1 && ((!is_seq_v<U> && !__is_pointer(U)) && ...)) explicit seq(U...)`;
`seq(cerastes_seq(T))`; `c_seq()`; `size`, `empty`, `operator[]`, `front`, `back`, `first`, `last`, `subseq`, `operator+`, `operator==`; all declared, none
defined; no data member; destructor implicit. `t1.cpp`: ghost locals default-constructed (`seq<int> a`, `= seq<int>()`), from elements (`= seq<int>(1,2,3)`),
copied (`= c`), converted (`= cerastes_seq(int)(cerastes_seq_new_(0))`), a ghost assignment `c = d + e`, lemmas called with a ghost local and with a temporary.
Result: errors for exactly the five declarations (lines 7 to 11) and for nothing else.

## 3. The proposed fix (commit 7 of the series): the destructor decides, the constructor does not

**Change.** `spec_only_variable_type_is_ok` accepts a variable whose type (an array of one included) is not a class type, **or a class type whose destructor is trivial**
(`!type_has_nontrivial_destructor`, which looks through bases and members; `types.h:988`), instead of `is_trivial_class` (trivially copyable, trivial default
constructor). So the class types that become acceptable are exactly the classes with any constructors (user-provided, declared only, with a body, template) and a trivial
destructor, which includes `cerastes::seq<T>`; a class with a user-provided, virtual, or non-trivial-member destructor stays refused. The error text changes to say
"a spec-only variable cannot have a destructor" (same error id, same line). Tests: the series' `GH-spec-only-class-type` (6 cases) keeps its destructor cases (2, 3, 4, 6) and
loses the constructor-only cases (1, 5), which move, with new cases, to the accepting test (`-class-type-ok`: a seq-like class in every shape of section 2, at block, file and
namespace scope; a constructor with a body; a copy; an array of one), and `GH-spec-only-gen`'s sibling gets an `rp` test whose class has declared-only constructors, so that the generated
C and C++ programs link and return 0 only when no ghost code was generated. Both configurations (C23 has no classes, so only the C++20 tests).

**Why it keeps item 14 (iv) and (vi): no constructor, destructor or temporary of a spec-only entity reaches generated code [R, with `CER_RELAX=2` as an uncommitted switch for the measurement, reverted]:**
- *Destructor.* The only thing in the IL that the front end builds outside the variable's own statements is the destructor call at the scope's end (a node that names the variable,
  which the name error of commit 4 refuses outside spec-only code) and the exception-cleanup frame it needs; both exist only for a non-trivial destructor (my predecessor's finding (4),
  commit 6). A trivial destructor builds neither. This is why the destructor is the test, and why the refusal stays for every class that has one.
- *Constructor, block scope.* The construction is in the variable's `stmk_init` statement (item 14 (iii): an unmarked statement that `statement_is_spec_only` recognizes by its variable),
  and the declaration statement; both generators skip them. Measured, `t2.cpp` (ghost locals of every shape of section 2 in a function and in a loop body, `lem(seq<int>(1,2), 3)`, `c = d + b`):
  the C generator's output (`cpfe`, `o2/t2.int.c`) has the function `f` with only `for (...) { x += i; }` and `return x - 3;`, no ghost declaration, initialization or call; the C++
  generator's output (`cpfe-cp`, `o2/out.cpp`) has the same, the ghost lines are blank [R]. Both programs have rc 0 from the front end.
- *Constructor, file and namespace scope.* `[[edg::r_ghost(seq<int> gfile = seq<int>(1, 2))]]` and `namespace N { [[edg::r_ghost(seq<int> gns)]]; }`: neither generator's output has the variable, an
  initialization routine, or a call (the same files) [R].
- *Class with a constructor that has a body, a polymorphic class, a class with a polymorphic member* (`t5.cpp`, `CER_RELAX=2`): the function bodies are clean in both generators. The C generator
  also emits the ordinary routines that the ghost code references (the constructor `C::C(int)` with its body, the implicit `W::W()` that calls `V::V()`, extern declarations of the `seq` constructors) [R: `o5/t5.int.c`];
  the C++ generator emits none of them. **This is not new:** at the tip, ghost code that calls any inline function (here `h`, called in a lemma body that a ghost statement calls) makes the C generator emit
  that function's definition as well [R: `v.cpp` run, `_Z1hi` defined weak in the output]. An ordinary routine that ghost code references is not a spec-only entity (item 14 (vi) names routines and variables that
  the attribute declares); for `seq<T>` the only residue is extern declarations of constructors never defined and never called.
- *What stays refused*, measured at the tip and unchanged: a ghost local with a non-trivial destructor, scalar or array [R: `GH-spec-only-class-type`'s cases pass, section 6 of report 2].

**Cost and risk.** One predicate and one message in `attribute.c`; test edits in two files of the series' own tests (the fork's tests, not cerastes's expectations); a new commit on `cerastes-ghost` (no rebase);
one more row for Audit F: constructor side effects are never run (the ghost code does not exist for the program), which is item 18 (i) and cerastes's, not the fork's.
**Fallback if you prefer the narrower rule:** accept only a class with a trivial destructor **and no data member, base or virtual function** (an empty class like `seq<T>`): it is the same predicate plus
`is_empty_class`-style checks; I do not propose it, since the destructor is what the generators cannot omit and the extra checks would only refuse harmless shapes (a class with members) that nothing needs.

## 4. A defect of the series found by the measurement (needs the same commit or its own): block-scope static ghost locals crash `cpfe`

`[[edg::r_ghost(static int si = x)]]` or `static int si = ext(x)` or `thread_local int si = ext(x)` as a ghost local in a function body makes the **C generating front end `cpfe` segfault at the end of
the file** (`fe_wrapup` -> `set_needed_flags_at_end_of_file_scope` -> `prune_needed_flag_il_walk`, `il_walk.c:1013`; the walked `a_dynamic_init` is freed memory, poison `0xdb`) [R: pristine `cpfe` rc 139, gdb backtrace; `cpfe-cp` rc 0; `--no_code_gen` rc 0].
Constant initializers (`static int sj = 3`), file-scope and namespace-scope ghost variables (even `static`), `extern` locals, and a `static` local inside a lemma's body are fine [R: eight cases run]. The same program with the
attribute removed (an ordinary `static int si = ext(x);`) does not crash [R]. cerastes's front end does not crash (the `--cerastes_walk` listing of `[[cerastes::ghost(static int si = ext(x))]]` prints, rc 0 [R: `cfe.sh`]),
so this is not a verifier risk, and cerastes refuses such locals (item 15), but a crash of the C generator on a program the series accepts is a defect of commit 3/6.
**Proposed fix:** refuse a block-scope spec-only variable that has not automatic storage duration (static, thread_local, extern) with a new specific error (`ec_spec_only_static_local`), at the scan,
with tests in `GH-spec-only-block`(-c) (the C23 case: `static` already reaches the same path; checked: C23 `static int si = 3` is accepted today, `= x` is a constant-value error). It is a positive rule (automatic only),
and the alternative (find the dangling allocation: a static local's dynamic initialization is allocated in a region that the scan of the injected null statement frees) is deeper in EDG's memory regions; I would not start it
without your word. **Decision requested: (A) the destructor rule alone, (B) A plus the automatic-storage refusal (my recommendation), (C) something else.**

## 5. Observations for Audit F's attack list (not defects of what cerastes uses)

- A ghost local that is a *reference* to a class with a non-trivial destructor (`const D0& r = D0(4)`) is accepted today (the class check looks at the type after `skip_typerefs`, a reference is not a class) and so is a lemma
  called with such a temporary; no destructor call node reaches the generated function body, but the C generator leaves a needless exception frame (`__curr_eh_stack_entry` setup) in the function [R: `o3`, `v.cpp`]: behaviour-neutral for the program, but not "nothing".
  The rule of section 3 does not change this; if you want it closed (a reference or lemma-argument temporary of a class with a non-trivial destructor refused), it is another small commit.
- Section 3's emitted-routines observation (inline and implicit constructors referenced by ghost code appear in the C generator's output).
- Predecessor's list (§7 item 3 of `edg-fork-report-2.md`) stands; added: static/thread_local ghost locals with dynamic initialization (section 4), reference ghost locals of non-trivial classes, a polymorphic class as a ghost local.

## 6. Left

Waiting for your decision (A, B or C). Then: commit 7, steps 2 to 5 as in the briefing. Box suites run in the uncapped window (before 05:00 UTC, now 02:10 UTC): I will run step 2 and the box suites
on the commit-7 tip if you answer soon; if not by about 03:30 UTC I would start the suites on `142bd33bd4` (the box run of the tip as it is), which stays valid as evidence for the series without commit 7, and rerun only the
changed-area `fn`/`fp` tests after commit 7. Say if you prefer otherwise.
Processes started: `cpfe`, `cpfe-cp`, `ninja -j6` (twice), `gdb`: all finished; none running [R: `ps`]. Experiment reverted: `git -C m4.5f3-fork status` clean, stock binaries byte-identical to `s1/pristine/` [R: `cmp`].
Context: about 80k tokens used.

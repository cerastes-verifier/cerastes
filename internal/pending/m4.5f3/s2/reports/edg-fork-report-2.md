# edg-fork report 2 (session 2): commits 7 and 8 of the series, and the two confirmations

Times from `date -u`: written 01:50 UTC on 2026-12-11. [R] = output I produced this session (command or file named), [I] = inferred.
Series `cerastes-ghost` in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork` is now **`01eea56abd`** (eight commits on the pin `f0ed5525af`); nothing pushed, no rebase, no trailer, nothing under `third_party/`; the clone's own checkout untouched.

## 1. The two commits [R: `git log`, tests run with `build/m4.5f3/s1/edg-fork/sftrun.py` and `rprun.py` on the rebuilt stock `cpfe`/`cpfe-cp`]

| # | SHA | Subject | Files |
|---|---|---|---|
| 7 | `a3c80c9391` | A spec-only variable can have a class type with a trivial destructor. [GH #?] | `attribute.c`, `error_msg.txt`, `ext_intf.rst`, `pending_changes/gh-spec-only-7-class-type.txt`, 3 test files |
| 8 | `01eea56abd` | A spec-only variable in a block has automatic storage duration. [GH #?] | `attribute.c/.h`, `statements.c`, `error_msg.txt`, `ext_intf.rst`, `pending_changes/gh-spec-only-8-storage.txt`, 4 test files |

**Commit 7 (record 0074 item 14 (vii)).** `spec_only_variable_type_is_ok` accepts a class type, or an array of one, exactly when `!type_has_nontrivial_destructor` (was `is_trivial_class`); `ec_spec_only_class_type` now reads
"%n has a class type with a non-trivial destructor: a spec-only variable cannot have a destructor" (same error id, same two sites: `statements.c`, `decls.c`). Tests (C++20; C has no classes):
`GH-spec-only-class-type` (rewritten, 8 cases, every one a destructor case with its own error at its own line: a destructor with a constructor, a destructor, a constructor-initialized one, an array, a member with a
destructor at file scope, a namespace-scope one, a virtual destructor, a base with a destructor), `GH-spec-only-class-type-ok` (5 cases: aggregates and arrays; a model of `cerastes::seq<T>` with declared-only,
constrained-template and converting constructors at block, loop, file and namespace scope with lemmas called with a local, a temporary and by reference; a constructor with a body, a defaulted destructor, class members;
a polymorphic class without a destructor of its own; pointer and deleted-copy classes), and the new `rp` test `GH-spec-only-gen-class` (the generated C and the generated C++ link and return 0 though the constructors have no
definition, and only without the ghost code). **Fails on its parent:** the 8 destructor cases (the message changed) and 4 of the 5 accepting cases fail on the parent's binary, case 1 passes (guard); the `rp` test's front end fails with 6 errors [R: runs with the saved parent binary].
All 21 earlier test files (the same runners): 0 failures [R].

**Commit 8 (item 14 (viii)).** New `spec_only_block_variable_storage_is_ok` (`attribute.c`) accepts `sc_auto` and `sc_register` and not thread-local; `finish_spec_only_statement` raises the new error `ec_spec_only_static_local`
("%n is static, thread-local or extern: a spec-only variable in a block must have automatic storage duration") on the variable's storage alone (constant initializers included). File and namespace scope untouched.
Tests: `GH-spec-only-storage` (C++20, 7 cases: static with constant and dynamic initializer, thread_local, extern, class type, in a loop, static constexpr), `-storage-c` (C23, 4 cases), `-storage-ok` (3 cases) and
`-storage-ok-c` (2): automatic locals of every initializer, file/namespace variables with any storage, and statics (dynamic initializers, thread_local, in a local class and in a nested block) in the body of a lemma. **Fails on its parent:** all 11 error cases fail on commit 7's binary, the 5 accepting cases pass on both (guards) [R].
The crash itself needs code generation, which the `fn` tests do not run; it is covered by the error cases (the program no longer reaches the generator).

## 2. The two confirmations (asked BEFORE committing 8; the answers decided it, and I committed 8 after them: this report is where they are written down)

Method: a **detector** build of the series' front end (an uncommitted experiment in `src/mem_manage.c`, reverted, `git status` clean): with `CER_MPROT=1` each freed memory block is poisoned as before and then `mprotect`ed `PROT_NONE`
on its whole pages and never reused, so any later read or write of freed memory in those pages faults at the access (the debug build otherwise only shows the 0xdb pattern, and reads of a flag or a scalar do not crash). Binaries kept in
`build/m4.5f3/s2/edg-fork/mprot/` (commit 7 plus the experiment). Runner `build/m4.5f3/s2/edg-fork/mp_all.py`: every case of every given test, full code generation, both generators (`cpfe`, `cpfe-cp`), the switch on, reporting any signal.
- **Validity of the detector** [R]: it reproduces the known crash (`static int si = ext(x)` ghost local: rc 139, as on the pristine binary); 79 ordinary `tests/changes` files (158 runs, both generators) show 0 crashes from it (the one file that crashes, `EDGcpfe22503`, aborts identically on the unmodified pristine `cpfe`).
- **(a) The statics in a lemma body, with a DYNAMIC initializer: run, and clean.** `static int s = ext(x); thread_local int t = ext(x + 1); static const int c = ext(x);`, and a local class with a static member function with a static local, a lambda with a static local, a nested block static,
  in a lemma that ghost statements call: both generators, detector on: rc 0, no fault [R: `s1/o6/lem.cpp`, `lem2.cpp`, `lem4.cpp`; the test `GH-spec-only-storage-ok` case 3 is the same shape]. (The initializers are `ext(x)` of a parameter: dynamic.) The lemma body is scanned as an ordinary function body and keeps its IL.
- **(b) The accepting class cases (commit 7's), on a detector build: clean.** All 21 earlier test files plus the 8 new ones, 370 runs (every case, `cpfe` and `cpfe-cp`, code generation on): 0 crashes; plus my own programs of report 1 (`t1`, `t2`, `t5`: block, loop, file and namespace scope classes with constructors, the polymorphic classes). No read of freed memory on any accepting path [R].
- **Cause (consistent with the evidence, one experiment, not a proof of the mechanism):** the `a_dynamic_init` of the static local lies in the function's memory region (region 2), which `pop_scope` frees at the end of the function body (gdb: `free_memory_region(2)` from `scan_function_body`, the freed block holds the address the walk reads). With the experimental
  switch that stops `lower_statement` from skipping the spec-only statement, the crash disappears (the name error of commit 4 comes instead) [R]. So the lowering of the statement that carries the initialization is what keeps the entry alive in the ordinary case; this is why the refusal, not a repair, is the rule: the skipped statement of a static local.
  Other paths that skip statements (the ghost expression statement) cannot declare a static local: a lambda is an error, and a statement expression with a dynamically initialized static is EDG's own error [R: `lem4.cpp` first form].
So **neither path reads freed memory; the refusal does not hide a defect on a path that stays open** [I for "every path": the paths I could construct are those above].

## 3. Where the box stands

The lane's directory on the box (`~/cerastes-edg-suites/`) no longer existed (the box is the same machine, user `matt`; `/home/matt`); I recreated it from the saved side-session scripts (`run.sh`, `cmp_run.py`, the `docker` shim) and a git bundle of the fork's `cerastes` (`92cf5497f3`) and `cerastes-ghost` (`01eea56abd`):
`~/cerastes-edg-suites/{tree,runs,shim,fork.bundle}` [R]. Box: 172 CPUs, 251 GB, load 1.5, 3 containers that are not ours (`cerastes-vlibc-shim*`, `fedora`), 0 zombies before my start [R].
Started 01:48 UTC: the recording run `rec1` (`edgy -W changes/GH-spec-only`, both 64-bit configurations, at `01eea56abd`, 96 jobs). Next: commit the `.rto` files (a new commit), then the two 64-bit suites once at that tip. Report 3 will carry them.

## 4. Audit F's attack list (kept current)

Predecessor's §7 item 3, plus: (1) static, thread_local and extern ghost locals are now refused (commit 8) with the crash as the reason; **file-scope static/extern/thread_local ghost variables are still accepted** (clean by the detector, and no IL is skipped for them); (2) a reference ghost local or a lemma-argument temporary of a class with a non-trivial destructor (accepted; the C generator leaves a needless EH frame; the orchestrator rules, no commit now) [R, report 1 §5]; (3) a polymorphic class as a ghost local (accepted: no destructor; the C generator emits the constructor routines and vtable data that the ghost code references); (4) the ordinary routines that ghost code references are emitted by the C generator (unchanged behaviour, shown with an inline function in a lemma); (5) a class whose destructor is trivial but whose constructor throws or has side effects: never run for the program (item 18 (i), cerastes's rule, not the fork's).

## 5. Left / open

Recordings (running), commit of the `.rto` files, the two suites, step 4 and the IL dumps (item 5 of your message: after the new tip is fixed), step 5's merge. I will also update `internal/upstream/attribute-registration.md` §5.15 with rows S7 and S8 (the main worktree, my file) at the end.
Processes: box run `rec1` in progress (I started it); local: none.

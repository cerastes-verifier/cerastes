# Audit A (M4.7 session 2): the soundness audit of Part A, before Commit 1. Time box: 120 minutes (Audit A's 90 and 30 of Audit X's)

You are the soundness-auditor, read-only: write your report only to `$S/audit-a/report.md` through a shell heredoc if
your tools allow it, else hand it back whole; hand back its path, the verdict (PASS / FAIL) and the blocking list.
`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s2`. Read `$S/briefings/common.md`
(the machine, the other live sessions, no advisor), then record `$W/internal/decisions/0076-function-pointers.md` items 1
to 8, 18 and "Not built", then the snapshot. **Never call the advisor.**

**The snapshot:** commit 66a6db66aab8146b4ed0243037758c605a99dd3b on the audit worktree `$S/audit-a-wt` (detached; its `build/` points at the frozen
binaries `$S/frozen/a1/`). The diff: `git -C $W diff fa759b07 66a6db66aab8146b4ed0243037758c605a99dd3b -- src scripts`. Run programs only from
`$S/audit-a/` with `$S/audit-a-wt/build/cerastes verify`; **at most 2 verifier runs at a time**.

**What the part does.** A pointer to a function type K is an integer (0 null, one positive number per converted
function). For each K the encoder writes a dispatcher `fnptr_call_<k>` whose body tests the pointer against each
converted function's number and calls that function directly, and falls back to a trusted bodiless `fnptr_ext_<k>`. A
call through a pointer is a call of the dispatcher. Silicon's proof of the dispatcher is the proof that each function
satisfies the type. In this part every K has the empty contract. Positions: parameters, arguments, locals whose address
is not taken (`const` too).

**Attack, each with a program (both modes where they differ), a wrong program that verifies being the one blocking
outcome that matters most:**
1. A conversion that the readers do not see, or read with the wrong K: every site of item 4 (argument, initializer,
   assignment, `?:` arm, operand of `==`/`!=` in code, contracts, `check`s, invariants), in parentheses, `&f`, the
   folded constant, under a cast, `_Generic`, a comma, `1 ? f : g`, a statement expression; a conversion in dead code; in
   the argument of a call through another pointer; in a function that is never called; in a `static inline` or an
   unverified body.
2. A value of one function type that reaches another without a refusal: `?:` typed by its first arm, enumeration
   types C takes as compatible, `char`/`signed char`, `int`/`long` of one width, array and function parameters after
   adjustment, `const` in parameters, a typedef in one declaration and the plain spelling in another, a redeclaration, a
   default argument in C++, `noexcept` function types in C++20, C and C++ linkage, `restrict`, `void` against `(void)`.
3. `seq_shape` before every new reader: a `cerastes_seq(T)` is a pointer to a function.
4. The dispatcher complete before each reader of the call graph (`internal/il-inventory.md`, "M4.7", (e)): a
   conversion or a call whose body is read last; a lemma; a conversion that only a contract holds; an implementer whose
   body is refused; an implementer that is only declared.
5. Recursion through a pointer in every shape: direct, mutual, through a pointer passed on, through a local, through a
   function reached only by a contract, through a measured function, a loop calling through the pointer; a cycle that
   the refusal misses would give a termination proof that is false, or an internal error.
6. The implicit atoms (string literals, `const` globals, `static` locals) of an implementer reach the caller through the
   dispatcher; they are a **set** on the two synthesized methods (an `owns(s)` twice makes a `requires` infeasible and
   every implementer's proof vacuous): try an implementer reached twice, two implementers that share a block, one that
   calls the other. Put `CERASTES_CHECK(0)`-like must-fail probes behind each: is any dispatcher's `requires`
   infeasible?
7. The sites that tell an enumeration apart (`internal/pending/m4.7/planning/survey-arrays-enums.md` section 6):
   ordering, conversions, `bool`, arithmetic, `switch`, `++`, an index, a count, a bound variable, a ghost local, a
   sequence element, a measure.
8. The trusted method's contract is the dispatcher's without `fp != NULL`; nothing else is trusted; no `inhale`, no
   range or other fact about a pointer. An empty dispatcher (no implementer) and one with a single implementer do not
   tell the caller more than the type does.
9. The category override: a row that fails inside a branch and is reported as `internal`, or not at all, or at a wrong
   line; an error in the dispatcher outside a branch (exit 3).
10. `uninitialized`, `null-dereference`, `unsequenced` on the callee expression.

11. **Record item 8's first two bullets** (built in this part, not in Part X: question 723, `$S/advisor-report-1.md` Q1): after a
   call through any pointer, the `static` locals of every **escaped** function (converted, or with a body and a name
   without internal linkage, `main` apart) and of all it reaches are unknown. Attack: a function the rule misses
   (linkage, C++ linkage, an unnamed namespace, `inline`, one reached only through an escaped one, one whose `static`
   local is a structure, an array, a `const` object, one with a string literal); a caller through K that keeps a value; a loop
   that calls through a pointer; the atoms equal on the two synthesized methods and a set. The old read of this rule:
   `internal/pending/m4.7/planning/advisor-read.md`.
12. **The fences.** Commit 1 is sound only because Part A still refuses a function pointer in the signature of a
   function without a body, in a global, a member, a result, a `static` local, an array element, behind `K **`, in an
   address-taken local, and in a function type's own parameters or result (`$S/edg-backend-b-report-1.md`, the table;
   the pins `tests/memory/negative/fnptr_fence_*.c`). Attack each with spellings the pins do not have (typedefs, `typeof`,
   `auto`, K&R style, a structure passed by value, a compound literal, C++ default arguments, references).
13. **What the builders name** (attack each): the dispatcher draws no `lifetime` row on what it passes on or returns
   (`lower.cpp`, `in_dispatcher()`; the claim: callers and implementers draw their own); `peel_fn_casts` (a cast the
   compiler generates between compatible function types is read through; can a cast the USER writes, or one that changes
   K, pass as such?); a use of a `const` local folded to the function's constant is read as the variable (its value at
   that point, also when the initializer is not a designator, in a loop, in a contract, shadowed names);
   `FnType::contracted`; the refusal of an `owning` `static` local beside K (`$S/edg-backend-b-report-2.md`): is there a
   block-carrying `static` it misses, and what happens then; two rows of one implementer with the same category and
   text (the driver's duplicate rule: is an error ever dropped?).
14. The lint (`scripts/lint_viper.py`, `lint_fnptr`): would it pass a file whose trusted method assumes more than the
   type gives, a dispatcher without a branch for an implementer, a `function-type` row that hides another category? Edit
   copies of emitted `.vpr`/`.map` files under `$S/audit-a/` and run it with `CERASTES_JOBS=1` (it counts as a run).

**Known, not a finding:** question 717's hole, a declared-only function that calls this unit back by name (record item 8,
third bullet; Part X closes it next).

**Regressions** are found by the differential (byte-identical regeneration, the rejection corpus), not by you. For each
finding: the program, the command, the output, blocking (a wrong program verifies, an internal error on a program a user
would write) or should-fix (fail closed), and the fix you would take. Say what you did not attack.

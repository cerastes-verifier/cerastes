# 0008 — `<cerastes.h>`: macros, spec functions, ordinary compilers

- **Status:** accepted for M2 (owner chose the `CERASTES_*` names, 2026-10-14)
- **Milestone:** M2 (2026-10-14)

## Context

plan.md M2 asks for:
- a header that makes annotated source build cleanly with ordinary compilers;
- the spec functions `owns`, `reads`, `old`, `forall` and `owns_range` in
  `namespace cerastes`;
- an answer to whether spec functions are declared only or trivially defined.

Either way, `predicate`/`pure` functions must never be emitted or called at
run time. The acceptance criterion: the same test files compile with Apple
clang (and GCC if installed) using `-std=c++20 -Wall -Wextra -Werror`,
without `__CERASTES__`, with zero warnings.

Probe facts (M2 Phase 1):
- **F1.** Spelled out, `[[cerastes::requires(…)]]` can never be warning-free
  under `-Werror`:
  - Apple clang 21 warns `unknown attribute 'cerastes::requires' ignored
    [-Wunknown-attributes]`.
  - GCC 16 warns `scoped attribute directive ignored [-Wattributes]`, and for
    statement attributes also `attributes at the beginning of statement are
    ignored`.

  So the macros must expand to nothing for ordinary compilers.
- **F3.** Diagnostics for a macro-expanded attribute appear at the macro's use
  site in the user's file, the same with `--sys_include` and `-I`. A real
  error inside the header is reported either way. `--sys_include` hides only
  the header's own warnings. `-I` and `--sys_include` give byte-identical
  walker output.
- EDG cannot parse several libc++ headers on macOS SDK 27 (0001), so the
  header must include no standard headers.

## Decision

1. **Names.** `CERASTES_REQUIRES(...)`, `CERASTES_ENSURES(...)`,
   `CERASTES_INVARIANT(...)`, `CERASTES_CHECK(...)`, `CERASTES_FOLD(...)`,
   `CERASTES_UNFOLD(...)`, `CERASTES_PREDICATE`, `CERASTES_PURE` and (M3, decision 0013)
   `CERASTES_DECREASES(...)`. They
   replace plan.md's `VF_*` (owner, 2026-10-14).
   - The macros are variadic, so commas inside lambdas and `forall` calls need
     no extra parentheses.
2. **Expansion.**
   - **What decides** (amended after the CP6 audit): the header expands the
     attributes when `__has_cpp_attribute(cerastes::requires)` (C++) or
     `__has_c_attribute(cerastes::requires)` (C23) is non-zero. That is true
     only in the cerastes front end, where the namespace is registered, and
     0 in clang and GCC.
     - An `#undef __CERASTES__` therefore cannot drop contracts.
     - The front end still defines `__CERASTES__` for user code, and
       reports any source-level change of it (`cerastes_macro_changed`,
       0006 item 10).
     - **The header fails closed under the cerastes front end** (amended
       2026-10-16 after the M3-3 audit, which showed that `-U__cplusplus`, or
       `#undef __cplusplus` before the include, made every macro expand to
       nothing and a false postcondition verify): when `__CERASTES__` is
       defined but the attributes are not available, the header stops the
       run with `#error`. M2 had avoided an `#error` so that the back end
       could report a positioned diagnostic; stopping the run is the safer
       choice, and the `#error` names the header line and the reason. *Since question 1020 (2026-12-23) it is a
       failing static assertion with the same text, no `#error`: 0011 item 4, "No annotation that changes the program beside it". A macro
       could take it away, so `_Static_assert` is a protected name (`annotation_macro_changed`), and so is `static_assert` where the program
       defines it before the header (C's `<assert.h>` defines it itself; after the header, rule R10 of 0074 item 13 refuses its lemmas).*
       `__CERASTES__` itself cannot be removed unnoticed (item 3).
     - **Changing the names the annotations depend on is rejected**, on the
       command line by the drivers (0011 item 2) and in the source by the
       back end (`annotation_macro_changed`, M3 re-look R4c): a `#define` or
       `#undef` anywhere in the unit, outside this header, of `cerastes`, an
       attribute name (`requires`, `ensures`, `invariant`, `check`, `fold`,
       `unfold`, `predicate`, `pure`, `decreases`), a spec-function name (`old`, `owns`,
       `reads`, `forall`, `owns_range`), `CERASTES_H`, a `CERASTES_*` macro,
       `__has_cpp_attribute`, `__has_c_attribute`, or a predefined macro
       (`#define ensures requires` turned postconditions into preconditions).
       The detection uses EDG's own record of the directives
       (`RECORD_MACROS_IN_IL`), so string literals, comments and inactive
       groups do not count. `__has_cpp_attribute` and `__has_c_attribute`
       are protected as predefined macros, not by name: `<sys/cdefs.h>`
       defines the one of the other language under `#ifndef`, which is
       allowed. A directive that changes no macro (an `#undef` of an
       undefined name, an identical redefinition) is not recorded by EDG and
       is harmless. The diagnostic is reported at the directive.
       *Amended in S5 (2026-10-28, record 0031 item 9):* in a system file
       (by EDG's flag, and in verify mode by path as well, 0011 item 4), an `#undef` of a predefined
       macro whose next directive for that name is a `#define` of exactly
       the predefinition's text, in the same inclusion and with no file
       included in between, is no change, and neither is that `#define`;
       glibc's `<stdint.h>` undefines `__INT64_C` and `__UINT64_C` and
       defines them again as the compiler does. Everywhere else, and for any
       other definition, the rule is unchanged.
   - **When the attributes are available:** each macro expands to exactly its
     attribute (0006). `CERASTES_PREDICATE` expands to
     `[[cerastes::predicate]] inline` and `CERASTES_PURE` to
     `[[cerastes::pure]] inline`.
   - **Otherwise:** the contract and statement macros expand to nothing, and
     `CERASTES_PREDICATE`/`CERASTES_PURE` expand to `inline`.
   - Rule for users: `CERASTES_PREDICATE`/`CERASTES_PURE` come first in the
     declaration, before `static`, `constexpr` and the return type. An
     attribute-specifier cannot appear in the middle of a decl-specifier
     sequence.
   **Amended by record 0074 item 18 (M4.5f3 session 3, Audit G):** the arguments' expansion is a channel by which
   `__COUNTER__` and `_Pragma` change the program cerastes reads and not the one another compiler builds; a program
   whose own files use either is refused (record 0074 item 18, "The preprocessor channel").

3. **`__CERASTES__` is defined by the cerastes front end itself** (the
   driver, not the wrapper script), so a direct run of the binary cannot
   silently drop every contract. The driver rejects attempts to undefine it.
   Ordinary compilers never define it.
4. **Spec functions are declared only, never defined:**
   ```cpp
   namespace cerastes {
   template <class T> bool owns(const T& place) noexcept;
   template <class T> bool reads(const T& place) noexcept;
   template <class T> const T& old(const T& value) noexcept;
   template <class F, class... Free> bool forall(F body, const Free&... free) noexcept;
   template <class T> bool owns_range(const T* first, decltype(sizeof 0) count) noexcept;
   }
   ```
   - **Why declared only.** A use at run time, or an emitted predicate that
     calls one, becomes a **link error** naming a `cerastes::` symbol. That
     enforces "never called at run time" with ordinary compilers. Trivial
     definitions (`return true;`) would let such calls succeed silently.
   - The functions are not `constexpr` and not `inline`, which avoids clang's
     `-Wundefined-inline`.
   - In attribute arguments they are unevaluated (0007), so EDG creates only
     declaration instances.
   - `forall`'s shape is the owner's choice (0006 item 9).
5. **`predicate`/`pure` functions are `inline` in both builds.** They have the
   same linkage in both builds and are not emitted unless odr-used. An
   unused `inline` function draws no warning from clang or GCC, whereas
   `static` would draw `-Wunused-function`. Their bodies may call spec
   functions. If a runtime call reaches one, the link fails.
6. **C.** In C23 mode the macros work, because `[[ns::attr]]` is valid C23,
   after a function declarator too. The spec functions are C++ only in M2. A
   C form waits for the memory model (M4.5).
7. **Where the header lives, and how tools find it.**
   - It is `include/cerastes.h` in this repository.
   - `scripts/cerastes-fe.sh` adds `--sys_include=$CERASTES_INCLUDE_DIR` (F3:
     use-site diagnostics are unaffected, and the header's own warnings are
     not repeated in every test).
   - Ordinary compilers use `-I include`.
   - The header includes nothing.
8. **Testing the acceptance criterion** (`native-ok`, `tests/README.md`):
   - Every positive annotation test, and every test that includes
     `<cerastes.h>`, also compiles with Apple clang, and with the
     highest-numbered GCC on `PATH` when one is installed.
   - Flags: `-std=c++20` (C: `-std=c23`) `-Wall -Wextra -Werror
     -U__CERASTES__ -I include -c`.
   - GCC is used when present, and its absence is reported. If `build/env.sh`
     names a GCC and it disappears, the test fails.
   - The GCC version is recorded in 0001, not pinned (Homebrew floats).

## Consequences

- **Pitfalls with ordinary compilers,** which the docs list and the tests
  show:
  - a parameter used only in a contract draws `-Wunused-parameter`, because
    the contract vanishes;
  - a local used only in `CERASTES_CHECK` draws `-Wunused-variable`. Use
    `[[maybe_unused]]` for such locals;
  - `if (c) CERASTES_CHECK(p);` draws `-Wempty-body`.
- **A link error naming `cerastes::owns` and the like** means that
  specification code is reachable at run time. The docs say so.
- **Multi-line macro invocations.** Errors in a multi-line `CERASTES_*`
  invocation are reported at the argument's own line and column once
  `FULLY_RESOLVED_MACRO_POSITIONS` is on (0006, Consequences). The walker prints
  original positions too. Tests keep invocations on one line for readability.

*2026-10-20: milestone numbers follow the renumbering of 2026-10-20 (plan.md: old M4 → M5, M5 → M6, M6 → M4.5 for C and M7 for C++, M7 → M8).*

*2026-10-27, amended by 0029 (M4.5a, effective from M4.5b1): item 6 — C gets the spec functions as `cerastes_owns`, `cerastes_reads`, `cerastes_owns_range`, `cerastes_owns_block`, `cerastes_live` (C23 variadic declarations), `cerastes_old` (a `typeof` macro) and `cerastes_forall` with a named predicate or pure function, declared in both modes (0029 items 3–4).*

*2026-10-28, amended by 0037 (M4.5b1b): item 6 — `<cerastes.h>` now declares, in both modes, `cerastes_owns(...)`, `cerastes_reads(...)` and `cerastes_live(...)` (`_Bool` in C; `bool`, `noexcept`, inside `extern "C"` in C++, so both modes name the same functions), `const void* cerastes_old_(const void*)` and the macro `cerastes_old(e)` = `(*(__typeof__(e)*)cerastes_old_(&(e)))` (`__typeof__`: clang++ and g++ refuse plain `typeof` in C++20), and C++ gains `cerastes::live(const T*)`. `cerastes_owns_range`, `cerastes_owns_block` and `cerastes_forall` are added by the sessions that give them a meaning (M4.5e1, M4.5d2). None is defined.*

## Amended by S17 (2026-12-24): contracts that also run

An opt-in, `-DCERASTES_RUN_CONTRACTS=1` or `=2` on the command line of an ordinary C++26 compiler, turns the contract macros into C++26's `pre`, `post` and
`contract_assert`, which that compiler checks while the program runs (Peter Dimov's suggestion; the owner, 2026-12-24; questions 1300 to 1313). Items 1, 2
("Otherwise"), 4, 5 and 7 above, 0006 item 8 ("never called by the program") and 0074's "no sequence is ever evaluated" describe a build without it and stay as
they are. Measured with g++ 16.1.0 and the pre-release 16.0.1 of 2026-03-22, which agree in every program (`internal/pending/s17/step0.md`).

1. **What runs.** Level 1: `CERASTES_REQUIRES` and `CERASTES_PRE` (`pre`), `CERASTES_CHECK` (`contract_assert`). Level 2: `CERASTES_ENSURES` and
   `CERASTES_POST` too (`post`, with or without a result name). Two levels because C++26 wants every by-value parameter that a `post` names to be `const` in
   every declaration. Every other macro is what any ordinary compiler gets; nothing runs for an invariant, `decreases`, `fold`, `unfold` or ghost code. In C
   the opt-in does nothing (C has no contracts, and one `-D` often covers a mixed project). In C++ a compiler without `__cpp_contracts` and a level other
   than 1 or 2 are an `#error`.
2. **It cannot reach the verifier.** The run-time forms are a second header, `include/cerastes_run.h`. `cerastes.h` includes it only when the opt-in is
   defined, the language is C++, the attributes are not available and `__CERASTES__` is not defined; its own text stands unchanged in the `#else`. So the
   front end never reads the second header, and an include of it by name is an `#error` (it wants `CERASTES_H` and no `__CERASTES__`). Besides, a `CERASTES_*`
   define is refused in the source (`annotation_macro_changed`, item 2) and as `-D` (0011 item 2). Both refusals have a pin. **What `cerastes verify`
   verified is the program built without the opt-in**; a build with it is a test of the annotations, in which predicates and pure functions are called.
3. **A clause** `E` becomes `nested_() || clause_{}(static_cast<bool>(E))`, in the namespace `cerastes::detail_`.
   - `nested_()` is true in constant evaluation (question 1306: the state below is thread-local) and while this thread evaluates another clause (question
     1305: a pure function whose contract names itself would never end); `E` is then not evaluated and nothing is judged.
   - `clause_`'s constructor, which runs before its argument, says "a clause is being evaluated" and clears the *mark* (item 4); its destructor clears both.
     The mark is set only while a clause is being evaluated, so a specification function called from ordinary code neither sets nor sees one.
     `operator()(b)` is `b || mark`.
   - A predicate that throws is itself a violation (the default semantic ends the program there; under `observe` the state is clean afterwards).
   - The message of a violation names the line of the macro's use, the first one for a clause over several lines, then the macro's name. It cannot name the
     clause: g++ copies the source text of the whole condition, which is the macro's own. `cerastes_run.h` is a system header to GCC (`#pragma GCC system_header`): without
     that, `-I` would print the expansion there and add ten lines of notes to every compile error. Warnings about the user's clause still appear, but for `-Wnonnull-compare`, which g++ places at the header's cast (item 10); that the header has none of its own is a test.
   - A pure function that names itself in its own contract is a member function, or one that a contract reaches through another function: in the contract of a
     function of a namespace neither g++ knows the function's own name yet, and the declaration does not compile.
4. **What cannot be evaluated sets the mark, and a clause that comes out false with the mark set is not reported** (question 1301).
   - `cerastes_old(e)` and `cerastes_old_value(e)` are *unknowns* of `e`'s type; `e` is never evaluated. C++26 has no entry values, and `old` as a function
     would evaluate its argument at exit, where the object may be freed: `cerastes::old` is deleted, with a message that names `cerastes_old`.
   - Every arithmetic, bitwise, shift and comparison operator with an unknown on either side, and `!`, `-`, `~`, `*` and `[]` on one, gives an unknown. The operand
     beside it is taken by reference.
   - An unknown converts, implicitly, to `bool` and to nothing else: that sets the mark and gives true. With a wider conversion a pure function would run on a
     made-up value; so `f(cerastes_old(e))` does not compile unless the parameter is a `bool` (it then gets true, with the mark set) or a template's `const T&` (the
     template then runs on the unknown itself, which may never end; `cerastes verify` refuses templates, 0012).
   - `cerastes_forall(f, ...)` sets the mark and gives true; `f` is not called.
   - *Ghost sequences,* in both spellings, stand consistently as **the empty sequence**: each operation sets the mark, the length is 0, `empty()` and `==` are
     true, an element is zero. So a pure function over a sequence, verified for every sequence, ends on this one, and its own guards protect its divisions and reads.
     (The plan had unknowns for the length and the elements: `cerastes_seq_len(s) > 0 ? ... f(cerastes_seq_drop(s, 1)) : 0` would then never reach its base case.)
5. **Atoms** (question 1302: "not contradicted", never "holds"). An atom is false for a null pointer **and after the mark is set**, else true.
   - `cerastes_owns(x)`, `cerastes_reads(x)` and the C spellings of the atoms over a pointer are macros that look at the mark first and only then at their
     operand; of a place they take the address and do not load it. `cerastes::owns(place)` and `cerastes::reads(place)` take a reference and its address behind an empty
     `asm`, because a compiler may assume that a reference is not null (question 1312). A member at a non-zero offset of a null structure is not seen as null.
   - *Why true is safe:* an atom stands only at positive polarity (0037 item 5: a conjunct, the right operand of `||`, an arm of `?:`; never under `!`, in `==`
     or as a condition), and so does a predicate. An atom that says true where the verifier has a permission never makes a clause of a verified program false.
   - *Why false after the mark* (question 1311): the clause can no longer be reported, so no later answer matters, but a later *evaluation* does. An unknown that
     counted as true may have chosen an arm that the program's real state does not choose: in `cerastes_old(p->n) > 1 ? cerastes_owns(p->n) && p->n > 0 : true` the
     function may have freed `*p`. False stops the evaluation in front of the read.
   - `cerastes_strlen(s)` counts to the terminator, after the mark too: 0 would be a made-up value on a path that may be the real one (`s[cerastes_strlen(s) - 1]`).
6. **"Never a false stop"** means: for a program that `cerastes verify` accepts, no clause is reported in the program built with the opt-in, but for the two forms named below under "Without a mark". Without a mark
   every other operand has its real value (the arithmetic of a clause has the obligations of 0022, so it does not overflow), and the atoms are only too true, at
   positive polarity; with a mark nothing is reported.
   *What remains:* after a mark the evaluation may be on a path that the program is not on. Whatever is undefined or endless there, and does not stand behind an atom
   that is evaluated after the mark, can go wrong in a correct program: a read or an index whose atom was answered before the mark (earlier in this clause or in
   another one), a division or an overflow, a pure function outside its `requires`. *The way out:* an unknown condition takes the first arm of `?:` and
   skips the right operand of `||`, so `cerastes_old(g) == 0 || E` and `cerastes_old(g) == 0 ? true : E` never evaluate `E`.
   *A ghost sequence* gives made-up values (zeros) on the path the program is on, too: `100 / cerastes_seq_len(s)` divides by zero, and a pure function whose `requires` excludes the empty
   sequence may never end. The way out: write the condition so that it holds its own for the empty sequence (`cerastes_seq_len(s) == 0 || ...`, a base case `<= 1`).
   *Without a mark* (the audit, items 1, 3 and 4): inside a C++26 contract every name is `const`, so an overloaded pure function may resolve to the overload for `const` and answer something else; `cerastes_old(e)` does not have `e`'s type
   under `sizeof` or `__typeof__`; predicates and pure functions cost what they cost, in time and in stack (a predicate over a list recurses once per node); at level 2 a function with a postcondition cannot end
   in a tail call, so a recursion that the optimizer turned into a loop needs its stack again. Under `-fsanitize=undefined` the C++ spelling `cerastes::owns(r->v)` with `r` null is reported (a reference bound to null, harmless as built); the C spelling is not.
7. **What is lost.** In `*p == cerastes_old(*p) + 1 && r > 0` a wrong `r` is not reported: the mark is set before `r` is read. Written first, or in a clause
   of its own, it is. A run that does not stop proves nothing.
8. **A guard of item 4 above goes under the opt-in:** a specification function called from ordinary code links and answers. Only `cerastes verify` still refuses it.
9. **One setting for a whole program:** an `inline` function compiled without the opt-in in one file and with it, or with another level, in another breaks
   C++'s one-definition rule.
10. **What does not compile** (each names the line; the way out is that file without the define (but item 9), or the attribute under `#ifdef __CERASTES__`). Known: contracts
    on virtual functions, in front of the declaration, before a trailing return type, on a later declaration only (so `<vlibc/stdlib.h>`; a bare `<stdlib.h>` compiles); a
    parameter that is not `const` in a postcondition; a ghost name in a clause; `cerastes::old`, `cerastes::forall`; `cerastes_old` as an argument (but for a `bool`), before `.` or
    `->`, as the index of an ordinary array, under a cast, or as an arm of `?:` beside an ordinary value of another type than `bool`; the address of a variable passed to a predicate that takes a
    pointer to non-`const` (a name is `const` inside a C++26 contract); a bare comma in a postcondition without a result name (`f<a, b>(x)`: the first part reads as the name).
    **Four forms compile and are not checked,** all by g++, with a plain `pre` too: a contract on a function type or a pointer to one (`typedef int step(int x) CERASTES_REQUIRES(x >= 0)`: C++26 has no contract
    there; a call through the pointer is checked only by the contract of the function it reaches); a `constexpr` function called with constant arguments at `-O1` and above; and a function that is *defined* in C, or in a file built without the
    opt-in: g++ checks a contract in the function's definition (`-fcontracts-client-check=pre` checks it in the caller; it works for a file that calls only functions defined elsewhere, and both compilers crash where a file calls a function
    that it also defines, if the contract has a temporary with a destructor, as ours has: `internal/pending/s17/gcc-client-check-ice.cpp`); and, when optimizing, a comparison with null that g++ takes as decided (a `nonnull` parameter, a reference's address, `this`), of which the
    system header also hides the warning (`cerastes_live(p)` is checked). The page says all four. A user's macro named `pre` or `post` defined after the include takes the contracts away.
11. **Tests.** `scripts/run_contracts.py` builds and runs `tests/run_contracts/` at `-O0` and `-O2` by the lines `// run-contracts:` (`tests/README.md`); the
    stage `run-time contracts` of `check.sh` (0016 item 17). A canary goes first: one program that must stop, one that must not; if either is wrong every
    result fails. Its self-test compares the two headers, so that a macro or function added to `cerastes.h` cannot be forgotten in `cerastes_run.h`. `--sweep`
    builds the verified tests that have a `main` with and without the opt-in and compares exit status and output: **a verified program that stops is a mistake
    of the header or a wrong verification**, and the second goes to the owner at once.

*Measured* (S17, Part C, on the header as committed; every `verified` test and doc example in C++20 mode but `tests/run_contracts`; g++ 16.0.1 and 16.1.0 agree in every count): of 3,145 programs 3,106
build at level 1 (98.8%) and 1,310 at level 2 (41.7%; 1,814 of the rest stop first at the `const` rule); every cause is in item 10. Of the 664 with a `main` 635 ran at level 1 and 302 at level 2 (29 do not link without the opt-in
either; 484 and 234 evaluate at least one clause), at `-O0` and `-O2`, and at level 2 with AddressSanitizer (g++ 16.0.1, `-O1`, leaks off): none stopped, ran out of time or behaved differently. The audit added the missing `const` to copies, on the header's first version
and with 16.0.1: 644 of its 693 ran, with the same result. The programs without a `main` (about three quarters) were
compiled, not run. The numbers and scripts: `internal/pending/s17/part-c/`.

*Considered and not taken* (question 1311): leaving the evaluation at the first unknown by `__builtin_setjmp` and `__builtin_longjmp`. It would close what item 6
leaves but for the cost, and it worked in one program; it makes every function with a clause one that calls `setjmp`, which is never inlined and a known source
of compiler errors in the user's own code.

*Not built:* real entry values for `old` (M8); a `forall` that runs; vlibc's own headers under the opt-in (the next vlibc session); reading standard contracts
in `cerastes verify` (beside M6: `internal/notes/standard-contracts.md`).

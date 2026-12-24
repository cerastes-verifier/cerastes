# S17, Step 0: what the two compilers do (2026-12-24; the orchestrator)

Compilers: **g++ 16.1.0** (image `gcc:16.1`, sha256:d8dec2859f96, container `s17-gcc161`, wrapper `tools/g++-16.1`: libstdc++ linked statically, the
programs run on this machine) and **g++-16 (Ubuntu 16-20260322-1ubuntu1.1) 16.0.1** of this machine. clang4's image `cerastes-e1d:26.04` has the same
pre-release (16-20260322-1ubuntu1). `__cpp_contracts` is 202502 in both. **No difference between the two in any program below.** Sources and raw
output: `step0/*.cpp`, `step0/0N-*.txt`.

1. **A violation** (`v.cpp`, `01-violation.txt`; -O0, -O2): stderr, then SIGABRT (134 from a shell, -6 from Python):
   ```
   contract violation in function int f(int) at v.cpp:6: n > 0
   [assertion_kind: pre, semantic: enforce, mode: predicate_false, terminating: yes]
   terminate called without an active exception
   ```
   The kinds are `pre`, `post`, `assert`. The line is that of the macro's use in the user's file; for a clause over several lines, the first (`text.cpp`).
2. **The text after the line is the MACRO's, not the user's** (`text.cpp`, `04-text.txt`): `cerastes::detail_::nested_() || cerastes::detail_::clause_{}(static_cast<bool>(__VA_ARGS__))`.
   g++ copies the source range of the condition; it is the user's text only when the whole condition is the macro's argument (`pre(__VA_ARGS__)`).
3. **Lambdas** (`lam.cpp`, `lam2.cpp`, `02-lambda.txt`): the plan's fact is too wide. A lambda WITHOUT a capture parses in `pre`, wrapped or not; one that captures a
   parameter does not (`use of parameter outside function body`); after `post(r :` none parses; in `contract_assert` all do. A second evaluation or a try block needs a capture: the design's
   reason stands. Statement expressions are refused in `pre` too (`05-leave.txt`, K=1).
4. **The expansion of the plan's §2** (`proto.h`, `null.cpp`, `03-null.txt`; -O0, -O2, -O3): `f(NULL)` under `cerastes_owns(*p)`, `p->a` (first member) and `p[n]` stops in every build; a
   `static_assert` over a function with a contract compiles.
5. **The C++ spelling can see null too** (`cppnull.cpp`, `06-cppnull.txt`; -O0 to -O3): `owns(const T& place)` that hides the address behind an empty `asm` stops for `f(NULL)` in every build, also inlined with a literal
   `nullptr`; `[[gnu::access(none, 1)]]` keeps `-Wmaybe-uninitialized` quiet for an uninitialized place. The plan had it answer true always.
6. **An evaluation can be left at the first unknown** (`jmp.cpp`, `05-leave.txt`, K=3; -O0 to -O3, -Wall -Wextra without a warning): `__builtin_setjmp` in the condition, `__builtin_longjmp` in a `noinline` function. Works in both,
   on this one program. A function that calls setjmp is never inlined (an `always_inline` one with a contract would be an error).
7. **apport** takes a core of every abort here (`core_pattern` is a pipe: `ulimit -c 0` does not stop it, a soft RLIMIT_CORE of 1 does): the lane must set it.
8. **A predicate that throws** (`throw.cpp`, `07-throw.txt`, asked for by the advisor): under `enforce` the exception is a violation (the text says `mode: predicate_false`, then `terminate called after throwing`) and the
   program ends with 134; under `observe` it goes on, and the state (`active_`) is clean for the next clause. `quick_enforce` at -O2 draws a `-Wmaybe-uninitialized` in the user's file, with the prototype.

The programs and raw outputs: `step0/`. The prototype `proto.h` is not the header that was built (record 0008, "Amended by S17", is the design).

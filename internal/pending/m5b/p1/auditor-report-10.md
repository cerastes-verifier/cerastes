# Audit B, Commit 3-T (type-transforming builtins), 2026-12-26, 18:00Z to 18:06Z

**Outcome: 1 blocking, 1 for your decision (older than the diff, outside it), 4 notes.** The gate itself holds: every written form I tried is refused. The "harmless" ways it does not see do verify wrong programs. All claims are [R] unless marked. Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-b/` (`run.sh`).

1. **BLOCKING: `internal/decisions/0011-verify-driver.md`, last paragraph ("No wrong program is known", "harmless, by the same reason").** A paste or a `-D` leads to a wrong `verified`.
   - `paste.cpp`: `#define P(a, b) a##b`, requires `n == 1`, ensures `r == 1`, body `int x = static_cast<P(__remove_, extent)(int[n++])>(3); return n;`. t1: **verified**. g++ 16 returns 2 (it evaluates `n++`), clang 21 returns 1.
   - The same through `-DRE=__remove_extent`: `static_cast`, `sizeof` (`vla1`), and functional and C casts (`vla5`, `vla7`; clang rejects `vla7`). All verified at t1; g++ breaks the contract in each.
   - `ub.cpp` with that `-D`: `static_cast<RE(int[7 / n])>(3)`, requires `n == 0`. t1: **verified**. g++ dies of the division by zero (SIGFPE).
   - The old pin verifies `direct.cpp`, the builtin written out. t1 refuses it, so the diff closes that form.
   - Cause: the bound is only in the function scope's `vla_dimensions` (`--il_display` shows the entry in `direct`, `ub`, `a_typeof`, `a_sizeof`), with no `stmk_set_vla_size`, the statement that `encode.cpp:48551` refuses. Variables, `static` and aliases of such a type are refused already.
   - **Fix I would take:** a gate that refuses any `a_vla_dimension` on a verified routine's scope (`encode.cpp:22896` already walks that list, for specification bodies only). It closes both ways and item 2. What it newly refuses in existing tests is not determined; a no-Silicon sweep settles it.
   - Alternative: add the 16 names to the formed-name and command-line routes (`scan_config_macro_text`). That leaves item 2 open.
   - Either way, correct the record's two sentences and add must-fail tests for `direct`, `paste` and the `-D` form.

2. **YOUR DECISION (soundness; also at the old pin; C++ only): the same hole with no builtin and no macro.**
   - `static_cast<__typeof__(((int (*)[n++])0)[0][0])>(3)` (`a_typeof.cpp`) and `(int)sizeof(((int (*)[n++])0)[0][0])` (`a_sizeof.cpp`): **verified** at t1 and pin. g++ 16 evaluates `n++` and breaks the contract; clang does not.
   - The C twins are right: gcc and clang agree with `verified`. It is GNU C++ only (`-pedantic-errors` rejects `a_sizeof` and `direct`).
   - Record 0020 (`side_effect_not_evaluated`; "`typeof` operands are never evaluated") does not hold for these forms in g++.

3. **Note, tests:** the diff has no must-fail test. It is owed by test-mutator-3's Part T, which was not finished when I looked.
4. **Note, `annotation_checks.cpp:2076`:** `g_type_transform_uses` is never cleared, while `check_annotations` resets `g_c`. No effect with one call per process [I].
5. **Note, universal names:** EDG gives only warning #967 for `__rem\u006fve_pointer`. All 7 spellings and positions I tried end in a front-end error, so no hole found; other positions not run.
6. **Note, over-refusal:** `int __decay = 3;` is EDG's own error, though g++ and clang accept it. The name is reserved; acceptable.

**Attack 1, the scan.** Refused at the name: splice, splice with a trailing blank, CRLF, after a comment holding a quote, after digit separators, a macro's list, a macro's argument, own header, `.inc` in a body, `#include` inside a macro's arguments, a header whose second reading holds the name. Refused by another rule: raw string, trigraph, stringizing, template.
**Types.** About 75 `__is_same` assertions over all 16 names (arrays, functions, cv, enumerations, `char`, `wchar_t`, `char8_t`): EDG accepts all, g++ 16 all those for names it has. Clang differs only on cv-qualified function types and lacks `__remove_reference`.
**Wrong programs through `-D`** (`__make_signed`, `__make_unsigned`, `__remove_cv`, `__add_pointer`, `__remove_all_extents`, `__decay`, `__add_lvalue_reference`): none verified. A contract on a function typedef survives `__decay` and `__add_pointer`.
**Attack 2, the gate.** Read: it stands before `check_program` and the lowering, behind the attribute gate. Run: a warning does not silence it; a refused run writes no `.vpr`; with `__COUNTER__` that report stands alone; with `#pragma GCC ivdep` the builtin is reported and the pragma is not (still refused).
**Attack 3.** `<type_traits>`, `<utility>` and `<cstdint>` users verify, as do near names (`__decay_`, `__make_signed_t`). No macro list in the include directories named in the binary holds a name, so I found no third unseen way there.
**No** inhale, assume or axiom in the diff.
**Not run:** test suites, lint, libc++ headers (the implementer's claim), the 20-file identity comparison. Nothing of mine is left running.


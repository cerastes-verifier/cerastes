# edg-backend-l4 report 1: header anchor measured, fixes built, frozen/l2 cut

2026-12-14. Nothing committed; no process of mine running. [R] = output I produced this session.

## Outcome
`CERASTES_LEMMA(G)` now expands (both readings) to a file-scope static assertion first, then (cerastes only) `[[cerastes::ghost(G)]];`. The fixes for should-fix 2, 3, 4(a), notes 6 and 10 are in. Built once on the il-analyst's marker; **frozen/l2 exists: `build/m4.5f3/s4/frozen/l2/`** (cerastes, cerastes-fe, cerastes-vir-selftest, cerastes-fe.sh, SHA256 beside: cerastes 73253881..., cerastes-fe 4f8e019b..., cerastes-vir-selftest 713f768a...). The proofs (step list of the briefing) are NOT yet run.

## 1. The header (`include/cerastes.h`)
Helper macro `CERASTES_LEMMA_ANCHOR_` (outside the attribute branch): C++ >= 11 and C23 `static_assert(1, "cerastes lemma");`; C11/C17 `_Static_assert(...)`; C89/C99 `__extension__ _Static_assert(...)`; C++98/03 `typedef char cerastes_lemma_anchor_[1];`. `CERASTES_LEMMA(...)` = `ANCHOR [[cerastes::ghost(__VA_ARGS__)]];` under cerastes, `ANCHOR` alone natively (it carries its own `;`). `CERASTES_GHOST` unchanged. [R: include/cerastes.h diff]
Measurement (gcc 15 and clang 21, `-Wall -Wextra -Wpedantic -Werror`, `-U__CERASTES__` natural; script `build/m4.5f3/s4/edg-backend-l4/m.sh`, `m2.sh`):
- The anchor alone compiles with every spelling in: gcc and clang C89, gnu89, C99, C11, C17, C23, gnu23; g++ and clang++ C++98, gnu++98, C++03, C++11 to C++26 [R].
- `static_assert` alone fails in C11/C17 (gcc and clang) and C++98/03; `_Static_assert` alone fails pedantically in C89/C99 (clang: always for C++); hence the four spellings [R].
- **The rest of `<cerastes.h>` is not clean below C23 and C++11 (it was not before my change: the same errors with the HEAD header)**: C < C23 `cerastes_owns(...)` "ISO C requires a named argument before '...'" (gcc pedantic, clang always), C89 comments and `'` in comments; C++98/03 `noexcept`, `decltype`, variadic macros [R: `u.c`, `u.cpp`, old-header compile]. So below C11 and C++11 the header as a whole does not compile; the anchor spelling there is for the anchor's own sake only.
- With the whole header + a lemma + a `CERASTES_GHOST` call, `-Wpedantic -Werror`: gcc/clang C23 and gnu23, g++/clang++ C++11 to C++26: rc 0 [R].
- Prefixes before the macro, native, C23 / C++11 / C++20, gcc and clang (all rc): none rc 0 (C23 and C++); `__attribute__((constructor))`, `[[gnu::constructor]]`, `alignas(8)` (C++) / `_Alignas(8)` (C), `__attribute__((mode(QI)))`, `[[noreturn]]`, `[[deprecated]]` all rc 1 in both languages on both compilers (MUST FAIL: holds); `extern "C"` rc 0 in C++ (rc 1 in C: not C); `__extension__` rc 0 in both [R: `m2.sh` outputs]. In C++98/03 the typedef anchor also refuses `constructor` and `mode(QI)` prefixes on both compilers [R].
- Audit L's probes on frozen l2 (`edg-backend-l4/probe/k.txt`, `j.txt`; each verified with `frozen/l2/cerastes verify`, native gcc/clang C23 or g++/clang++ C++20 `-Wall -Wextra -Wpedantic -Werror`): k01.c, k02.c, k04.c, k06.c, k01x.cpp, k02x.cpp **VERIFIED by cerastes and refused by both native compilers** (a prefix is no longer able to bind natively to the next declaration: native refusal is the intended fail-safe); k03.c (the `constructor` is on `init`, not before the macro) refused by cerastes (unsupported attribute), compiles natively; k05.cpp (`extern "C"` prefix) compiles natively; cerastes reports its own program's `check` failing (rc 1: not a prefix effect). j-set: 30 verified (of 48), 18 refused by EDG/cerastes (attributes not allowed here, expected identifier, etc.); of the verified, native-compiling with both compilers: j34.c (`__extension__`), j32.cpp (`extern "C"`), j33.cpp (`extern "C++"`), j34.cpp; j06.cpp (`extern "C" extern "C"`) compiles with g++, refused by clang++ (duplicate specifier); all other verified ones refused natively [R].
- "Does a file-scope static assertion change anything else": walker/verify comparison is part of the proofs (cmpwalk, regen): NOT yet run.

## 2. Fixes (compile-checked, built)
- Should-fix 2: `lemma_local` (encode.cpp) puts the local in `cx_.vars` and out of `cx_.rejected_vars` while its initializer is read (as `ghost_local` does); a failed read re-inserts it. `int x = x + 1;` and `int *q = q;` now give `unsupported_declaration`, "a local variable used in its own initializer" at the declaration [R: `edg-backend-l4/s1.c`, `s2.c`].
- Should-fix 3: `mark_ghost_values` scans the arguments of a placed lemma-call statement with `scan_ghost_value` (annotation_checks.cpp): `p/w/w01.c` and `w02.c` now both `annotation_side_effect` [R].
- Should-fix 4(a): in the contract loop (encode.cpp, `clause_at`), a lemma's clause (a routine that `routine_is_spec_only`) takes the position of its expression `arg->position` (the clause's own line), an ordinary function's stays `a->position`. `p/b/b06.c`: notes at 12 and 11 (were 8); `c20.c`: 8 (was 5) [R]. Only the note/clause location of a lemma changes (the Viper positions of lemma tests move: expected in regeneration).
- Note 6: the top-of-loop insertion into `ghost_routines_read_` is gone; a lemma is inserted at the top of `function_of` (read or refused with a report there), on the two reserved-name `continue`s and at the refusal of "a lemma that is also a pure or predicate function". Whether a valid lemma anywhere is now flagged unread is to be seen in the test run [I until the run].
- Note 10: `internal/il-inventory.md` Part L row `if`/`else` states the compiler-generated `stmk_block` around an unbraced arm (checked in `p/il/i01.il`, `i02.il`).
- Item 7 (one error per refused form): **not done**.

## Checks
`clang-format --dry-run -Werror` on encode.cpp, annotation_checks.cpp, include/cerastes.h: clean; GCC 15 (`gcc15/cmds.txt` flags) on encode.cpp and annotation_checks.cpp rc 0 [R]. Build: `flock build/m4.5f3/build.lock cmake --build build/cmake` ok [R].

## Waiting
Next: proofs into `build/m4.5f3/s4/l2/` and report 2 (state file `edg-backend-l4-state.md`). Awaiting the orchestrator's go (and the regeneration directory conventions).

# Audit L2 (M4.5f3 session 4, Part L fix round, build l2b): auditor report 3

Written 2026-12-14, 16:01 to 16:25 UTC. Read-only: I wrote only under `build/m4.5f3/s4/audit-l2/` and this file. No process
of mine is running. [R] = code I read or output I produced this session (probe named); [I] = inferred.
Paths are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/` unless they start with `/`; probes are
`build/m4.5f3/s4/audit-l2/p/<dir>/<name>`, each with its output beside it (`<name>.out`, last line `exit=<status>`); native
results in `audit-l2/nat-aw.txt`, `nat-jk.txt` and `<name>.<compiler>.log`. Binary: the audit worktree's `build/cerastes`,
sha256 `8f611894...` = `frozen/l2b/SHA256` [R].

## Verdict

**NO BLOCKING FINDING. No route of the prefix class found; no wrong verification found. 3 should-fix, notes.**
328 verifier runs (326 on l2b, 2 on `frozen/base`), 117 verified on l2b, each accounted for (section 4); none ended in exit 3
or a timeout. The anchor does what the owner's answer says: before `CERASTES_LEMMA(...)` every prefix I tried either is a
hard native error (no `-Werror`, no `-pedantic` needed) or leaves the native program unchanged, through a wrapper macro,
across an include boundary, and in every language mode in which a lemma program compiles natively at all.
Two things are for the orchestrator to judge against the cap, with my reading: finding 1 (a lemma can still be written
with no anchor; the `;` protects it, not the anchor) and finding 2 (an OpenMP directive in attribute spelling; it is in the
base binary and needs no lemma). I do not count either as the capped class; the reasons are with each.

## 1. Should fix

1. **A lemma is accepted without the anchor: file-scope `CERASTES_GHOST(G);` and the raw `[[cerastes::ghost(G)]];`.**
   `CERASTES_GHOST(void lem(int n) CERASTES_ENSURES(...) { });` at file scope verifies as a lemma (`p/a/a12.c`, `a12x.cpp`),
   so does the raw attribute (`a13.c`, `a13x.cpp`), each also with a prefix: `__attribute__((constructor)) CERASTES_GHOST(...);`
   (`a03.c`, `a03x.cpp`), the raw form (`a01.c`, `a01x.cpp`), `;;` (`a07.c`), `__extension__ __attribute__((constructor))`
   (`a18.c`), `extern "C"` (`a21x.cpp`, `a23x.cpp`), and with a second attribute in the same declaration (`p/s/t13.c`,
   `t14.c`, `t17.c`) [R]. For these spellings the amended item 13 sentence ("`CERASTES_LEMMA(G)` is, in both readings, a
   file-scope static assertion") says nothing: the prefix binds to the lemma's attribute-declaration for cerastes and to the
   empty declaration that the same `;` ends for another compiler.
   **Why I do not count it as the capped route** [R]: the `;` is in both readings, so the prefix never reaches the next
   real declaration; every spelling with the `;` dropped is refused by the front end (#1835 "does not apply here", #2470:
   `a02.c`, `a04.c`, `a05.c`, `a06.c`, `a14.c`, `a19.c`, `a20x.cpp`, `a24x.cpp`, `p/w/w06.c`, and the C++ twins), and every
   accepted one is natively either refused (g++-16: "declaration does not declare anything", `a01x`, `a03x`) or runs with
   exit 0, the program unchanged (gcc-16, clang-21, clang++-21: "empty declaration" / "extra ';'" / "unknown attribute"
   warnings). **What is not structural:** "an empty declaration with prefix P means nothing natively" is measured for
   `constructor`, `__extension__`, `extern "C"` and the forms of finding 2 only. Closing it: refuse a spec-only routine whose
   attribute-declaration is not `CERASTES_LEMMA`'s expansion (the token scan knows the macro), or state the `;` argument in
   item 13 for these spellings; either way with must-fail pins. No test pins a file-scope `CERASTES_GHOST(<function>);`
   either way [I: by grep of `tests/`].
2. **An OpenMP directive in attribute spelling is accepted where the pragma is refused (in the base binary too; not
   Part L's).** `[[omp::directive(threadprivate(g))]];` and `[[omp::directive(declare target)]];` alone at file scope verify
   (`p/v/u01.c`, `u08.c`: warning #169-D; `u05x.cpp`: no warning; `frozen/base/cerastes` verifies `base_u08.c` and
   `base_u05x.cpp` too) [R]; before the macro they verify silently (`p/o/o01.c`, `o01x.cpp`, `o02.c` to `o05.c`) [R]. The
   same directive as `#pragma omp ...` is refused (#161, `p/g/g06.c`, `g11.c`) and the attribute on a function is refused
   (`unrecognized_attribute`, `p/v/u07.c`) [R]. Natively before the macro: gcc-16 `-fopenmp` refuses all five; clang-21
   `-fopenmp -fsyntax-only` accepts `threadprivate(g)` and `declare target` (`o01.c`, `o04.c`) and refuses `declare simd`,
   `declare variant`, `begin declare variant` [R]. **Not the capped class in my reading:** the directive is accepted with no
   lemma in the file, it binds to no declaration (a name, a region), and the two that clang accepts do not change a
   single-threaded host program [I]; no wrong verdict built. It is a hole in decision 0011 item 7's rule (an unrecognized
   attribute "would be ignored") for an attribute-declaration: the IL keeps no entry for it. Also `[[nosuch::attr(1)]];`
   alone and before a file-scope ghost attribute (`u03.c`, `u04.c`, `u04x.cpp`, `u06x.cpp`) [R].
3. **`LemmaAnchorTests` (`scripts/test_run_tests.py`) checks "refused" under `-Werror`.** Its must-fail compile uses
   `-Wall -Wextra -Wpedantic -Werror`, so a prefix a compiler only warns about (and then builds) would count as refused, and
   the "at the lemma's line" regex would match the warning [R: the diff]. Today the property holds without it: I compiled
   Audit L's 36 verified prefix probes with no `-Werror` (`nat-jk.txt`) and mine with none (`nat-aw.txt`): hard errors, save
   the five harmless ones below. The class runs green here (7 tests, OK) [R]. It also runs C23 and C++20 only; section 3
   has the other modes. Suggest: the must-fail compile without `-Werror`.

## 2. Notes

4. **Invariant 2 at the snapshot.** The pins of fixes 2 and 3 (`tests/annotations/negative/lemma_reject_local_own_initializer.c`,
   `lemma_reject_call_argument_increment.c`, `..._increment_in_lemma.c`) are in the working tree, not in
   `refs/tmp/f3-s4-snap-l2b` [R: `git grep` on the snapshot, `grep` on the tree]; not run by me (one-runner rule). No test
   under `tests/` writes a prefix before `CERASTES_LEMMA` (cerastes verifies such a file; the property is native and pinned
   only by `LemmaAnchorTests`) [I: by grep].
5. **`#define static_assert(c, m)` in a verified C file empties the anchor in both readings** (`p/a/a31.c`: verified with
   warning #169-D; native exit 0; clang `-Wkeyword-macro`). The prefix then binds to the remaining `;` in both readings, and a
   redefinition that opens a bracket puts the lemma inside it, where it is refused (`p/s/`). Harmless; the C++ twin is
   refused (#1835). `annotation_macro_changed` covers `CERASTES_LEMMA_ANCHOR_` itself, before and after the include
   (`p/s/s44.c`, `s45.c`) [R].
6. **`#ifdef __CERASTES__` hand-made lemma macro: verified, native exit 2** (`p/a/a30.c`, gcc-16 and clang-21, 0 warnings)
   [R]. This is k01's shape with a user macro; record 0074 item 18 says it is by design ("code under `#ifdef __CERASTES__` is
   what cerastes reads ... not this rule's") and `doc/.../ordinary-compilers.adoc` offers the macro for the user's own
   `#ifdef`. Listed so that it is a decision seen with this program, not a rediscovery.
7. **A state pragma on the line after the lemma is in effect when the lemma is parsed** (`p/g/g08c.c`: `#pragma GCC
   target("avx2")` after the lemma gives "an attribute other than a contract clause on a lemma" at the lemma's line): the
   attribute's argument is parsed after one token of look-ahead. Fail closed; the message does not name the pragma.
8. `src/backend/encode.cpp:8349` (`function_of` fills the sweep's set): also reached for a callee (`callee_for_call`,
   `:28120`, `:28137`, `:28154`), so a called lemma counts as read before the run loop meets it. Not less closed than l1
   (which filled the set at the loop's top for every routine); a lemma without a body is still refused by the loop
   (`:39028`). No program found [R: code; I].

## 3. The attacks

| attack | outcome | probes |
|---|---|---|
| 1. raw spelling, `;` dropped or doubled | finding 1; `;` dropped: refused in C and C++; doubled: verified, native exit 0 | `p/a/` (41 runs) |
| 1b. before the macro | `constructor`, `[[gnu::constructor]]`, `__attribute__(())`, `[[]]`: verified, **native hard error** on both compilers; `__extension__`: both accept, exit 0; `constructor __extension__`: refused (#40); Audit L's `p/j/`, `p/k/` again on l2b: 36 of 56 verified, natively only `__extension__` (C, C++), `extern "C"`, `extern "C++"`, `extern "C" extern "C"` compile, each exit 0 | `p/a/a08.c` to `a17.c`, `p/j/`, `p/k/`, `nat-jk.txt` |
| 2. wrapper macro, include boundary | prefix outside or inside `#define L(...) CERASTES_LEMMA(__VA_ARGS__)`, through `#define L(x) PFX x`, at the end of a header before the lemma, before an `#include` whose first line is the lemma, a header whose last line (no newline) is prefix and lemma: all verified, **all native hard errors** (gcc-16, clang-21, g++-16, clang++-21); a wrapper of `CERASTES_GHOST` without `;`: refused | `p/w/` (13 runs), `nat-aw.txt` |
| 3. pragmas | 34 forms, each on the line before and the line after the lemma: **the same verdict in both positions for all 34**. Accepted in both: `GCC visibility push`, `pack(1)`, `STDC FENV_ACCESS`, `STDC FP_CONTRACT`, `GCC system_header` (primary file: warning #2320-D), `GCC push_options`, `push_macro`, `ident`, `once` (states and regions, the same for both readings [I]; native not run). Refused in both: `weak`, `redefine_extname` (`unsupported_declaration`), `_Pragma` (`preprocessor_state_change`), `omp declare simd/target/variant`, `acc`, `clang attribute push`, MS forms (#161), `GCC optimize`, `ivdep` (#1675), `GCC target` (note 7). Attribute spelling of OpenMP: finding 2 | `p/g/` (68 runs), `p/o/` |
| 4. the four fixes | a lemma local in its own initializer: `unsupported_declaration` at the declaration in 18 probes (`x`, `a + b`, shadowed global, shadowed parameter in an inner block, `0 ? x : 1`, `1 \|\| x`, `*&x`, `&*q`, `int x{x}`, `int(x)`, `static_cast`, in an `if` arm, a second local reading the refused one), other refusals for the comma, `x = 1`, `_Generic`, `noexcept`, `old`; `sizeof(x)`, `sizeof x`, `_Alignof(x)` read no value and give the right verdict (`f04.c`, `f19.c` verified; `f31.c`, `f32.c` fail as they should); controls `f21.c` verified, `f22.c`, `f25.c` fail. Lemma-call arguments: 24 effect forms in C and 7 in C++ all refused at the statement's line (`annotation_side_effect` in 25; the comma, a call, a statement expression, a VLA `sizeof`, a lambda, `new` and a nested lemma call by their own tags), every argument position; controls `lem(x)`, `lem2(x, *p)`, `lem(x + 1)` verified. Clause notes: `b06.c` 12 and 11, `c20.c` 8, `c21.c` 12, C++ alike; the ordinary function's unchanged (25) | `p/f/` (31), `p/e/` (36), `p/b/` |
| 5. the anchor | in a struct, union, class, class template body (#2274), a block, an `if` body, a `switch`, a member function, a lambda (#1835, #65, #525, #3622), an enumeration, a parameter list, an initializer, a `for`, between declarator and body, nested in a lemma: refused; a namespace, unnamed and inline too, `extern "C" { }`: refused by the lemma rule; `export` with and without a module, `template<>`, an `auto` parameter, a template lemma: refused; `static`, `inline`, `constexpr` lemma: refused; three lemmas on one line: verified. The ghost attribute before a variable, struct, enum, typedef, namespace, `using`, linkage block, `asm`, `static_assert`: refused; two ghost attributes in one declaration: #3619. An attribute after the macro binds to the next function in both readings and is refused there (`s43.c`). Directives inside the macro's argument act in both readings (`s41.c`: check fails, native exit 2) | `p/s/` (56 runs) |
| 5b. what else cerastes reads | `--cerastes_walk` of the macro and of the raw attribute (no anchor) on the same lines: identical but for the lemma's own columns, C23 and C++20; the Viper of a three-lemma program: no `inhale`/`assume`, no static-assertion row in the map, no `1 != 0`, marker `// C/C++ lemma` on each lemma method, C and C++; `#define true false` before a lemma in C++: #1574; `extern "C" CERASTES_LEMMA(...)` then `int g2 = 4;`: same verdict as without the prefix | `p/o/wa.c`, `wb.c`, `wax.cpp`, `wbx.cpp`, `p/v/v21.c`, `v21x.cpp`, `v01x.cpp`, `v02x.cpp`, `p/a/a34x.cpp` |
| language modes (native) | a clean lemma program compiles with gcc-16 in gnu89, c99, gnu99, c11, gnu11, c17, gnu17, c23, gnu23, with clang-21 in c23 and gnu23 only, with both in C++11 to C++26; in **every one of those** `__attribute__((constructor))` and `__attribute__((unused))` before the macro are hard errors. gcc c89, clang below C23 and C++98/03: the header itself does not compile (as report 1 says), so the typedef spelling and clang's `_Static_assert` spellings are not reached by a program that includes it | `p/m/` |

## 4. The 117 verified runs

`p/a` 24: 8 natively refused by both compilers (`a08`, `a09`, `a11`, `a15`, `a16`, `a33`, `a08x`, `a16x`); 15 native exit 0 with
the program unchanged (`a01`, `a03`, `a07`, `a10`, `a12`, `a13`, `a18`, `a31`, `a12x`, `a13x`, `a21x`, `a22x`, `a23x`, and
`a01x`, `a03x` with clang++ while g++ refuses); `a30` is note 6. `p/w` 12: all natively refused. `p/j`, `p/k` 36: 31 natively
refused, 5 unchanged. `p/g` 18: nine pragmas, both positions. `p/f` 3, `p/e` 4, `p/s` 4 (`s21`, `t13`, `t14`, `t17`), `p/v` 10
(`v21`, `v21x` and finding 2's baselines), `p/o` 6 (finding 2).

## 5. Claims reproduced, and not

Reproduced [R]: the binaries are `frozen/l2b`; `build/cerastes-vir-selftest`: "4435 lowering cases written, 1162 rejection cases
checked, 0 problems", and `diff -rq l2b/selftest audit-l2/selftest-out` is empty; the header's measurement in substance (the
prefix matrix without `-Werror`, the modes above; `-Wpedantic -Werror` cleanliness not rerun); Audit L's `p/k`, `p/j` on the new
build (report 1 says 30 of 48 `j` verified: I counted 36 of 56 over `j` and `k` together, the same five native survivors);
`k05.cpp` fails its own `check`, with and without the prefix (`v01x.cpp`, `v02x.cpp`); fix 2 (no exit 3 in any run), fix 3
(`annotation_side_effect`), fix 4 (a) (the lines above); the anchor macro's protection (`s44.c`, `s45.c`); the C++ literal `true`
leaves no assertion in the Viper; `LemmaAnchorTests` green in the audit worktree (7 tests).
Not reproduced (not run: time, the one-runner rule): the regeneration and `vprdiff` (10493 identical), `rejections.py`,
`rejtexts.py`, `cmpwalk.py`, `--check-headers`, the GCC 15 compile, `clang-format`, the lemma tests through `run_tests.py`,
note 10's inventory row beyond reading the changed line.

## 6. Not determined

- Whether some prefix that the front end accepts before a bare attribute-declaration means something natively on an empty
  declaration (finding 1): settled by refusing the anchorless spellings, or by a list of what EDG accepts there, each compiled.
- Native effect of the nine accepted state pragmas next to a lemma (I argue they cannot differ; not run).
- `[[omp::directive(...)]]` before the macro with clang and no `-fopenmp` (not run), and whether any OpenMP directive that
  clang accepts there changes a sequential program (finding 2).

## Files

Report: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/auditor-report-3.md`.
Probes, outputs, native logs and binaries, scripts (`run.sh`, `nat.sh`, `show.sh`), `state.md`, `selftest-out/`:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s4/audit-l2/`.
Nothing else written; nothing committed; no process left (the `build/cerastes verify nested.cpp` and its `java`/`z3` running in
the session worktree at 16:20 UTC are not mine).

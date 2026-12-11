# Audit G4 (M4.5f3 session 3): third re-read of the preprocessor-channel fix, auditor report 7

Snapshot `295e4382` (`refs/tmp/f3-s3-snap-g3..refs/tmp/f3-s3-snap-g4 -- src internal`). Audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, frozen g4b binaries. Their sha256 first 12
are cerastes 10de01278330 and cerastes-fe 280ff55fa2c9, the same as `frozen/g4b` [R]. Read-only, about 30 minutes,
2 verifier runs, run one after the other; nothing left running.

Probes, notes and outputs are in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s3/audit-g4/`:
- `v.sh <abs-file> <c23|c++20> [driver args]` runs verify; `main_f.c` is the native driver; the native binaries are in `nat/`.

[R] = I read it in the code or saw it in output I produced. [I] = inferred.

## Verdict

**Blocking: 1. Should fix: 2. Notes: 3.** The class is **not** closed.

The fixpoint rests on one premise: "the preprocessor forms an identifier only by pasting tokens, and a pp-number with a
`.`, `+`, `-` or `'` cannot be pasted onto an identifier". That premise is false for EDG.

When a paste result is not one valid token, EDG warns (`#1665-D`, a discretionary warning) and lexes the joined text
again. So an identifier hidden inside a pp-number reaches the token stream, and is expanded or executed. Examples:
- `1e+_Pragma` becomes `_Pragma`.
- `1e+__COUNTER__` becomes `__COUNTER__`.

The scan reads such a pp-number as one token that is not identifier-only. It neither refuses the identifier nor adds it
to the pool.

A program with no `-D` and no system header verifies while its native builds break the `ensures`.

A second, narrower route goes through a number that the front end makes itself: `__has_cpp_attribute(...)` gives `201907L`.

## Findings

1. **blocking: an invalid paste lets EDG lex an identifier out of a pp-number (`X ## 1e+_Pragma`).**
   - Where:
     - `src/backend/pp_scan.cpp:264-298` reads `1e+_Pragma` as one pp-number. It reports no identifier, and the pp-number is not identifier-only, so it enters no pool (`:291`).
     - `src/backend/annotation_checks.cpp:2139-2147` states the premise.
     - `third_party/edg/src/lexical.c:16255-16283` (`check_for_invalid_macro_concatenation`) shows EDG keeps the tokens of the re-lexed text and issues only `es_warning` outside strict mode [R].
   - Probe `audit-g4/q01_invalid_paste_pragma.c` (C, no `-D`, no system header besides `<cerastes.h>`):
     ```c
     #define CAT(a, b) a##b
     #define X1e 0
     #define N 1
     int f(void) CERASTES_ENSURES(r, r == 1)
     {
       CERASTES_GHOST(int g = CAT(X, 1e+_Pragma)("push_macro(\"N\")") 0);
     #undef N
     #define N 2
       CERASTES_GHOST(int h = CAT(X, 1e+_Pragma)("pop_macro(\"N\")") 0);
       return N;
     }
     ```
     - `cerastes verify --std=c23`: **verified**, exit 0, with only two `warning #1665-D` [R] (`audit-g4/q01.txt`).
     - gcc-16 -std=c23 and clang-21 -std=c23: `f() = 2` [R]. The ghost is empty there, so the invalid paste is never performed and nothing refuses it.
     - Walk mode, file-scope form `audit-g4/e05.c`: `-E` ends with `int r = 1;` after a `#define N 2`, so EDG executed the re-lexed `_Pragma` [R].
     - The same route also gives `__COUNTER__` (`1e+__COUNTER__`) and any tainted name, and it gives pieces: a re-lexed `__COUN` can be pasted again [I].
     - The same split needs only `.` or `'` in place of `e+` (`1._Pragma`) [I].
   - Fix, either or both:
     - (a) Make `ec_concat_yields_invalid_token` (1665) an error in the cerastes configuration, e.g. `--diag_error=1665` among cerastes-fe's fixed options. gcc-16 and clang-21 refuse an invalid paste already, so no program a native compiler builds through that paste is lost [I]. This also covers walk mode.
     - (b) Have `pp_scan` report every identifier run inside a pp-number (after `.`, `e±`/`p±` or `'`) as a written identifier and a pool piece, in the own files and in the replacement lists. This over-refuses only numbers like `1._x`.
   - Pins: q01 in c23 and c++20, a `1e+__COUNTER__` variant, a `1._Pragma` variant, and a piece variant (`XCAT(CAT(X, 1e+__COUN), TER__)`).

2. **should fix: a number the front end makes that no list holds and the digit-run rule does not cover (`__has_cpp_attribute`).**
   - Where: `annotation_checks.cpp:2218-2236`. A piece may be a pool token or a pure digit run.
   - EDG expands `__has_cpp_attribute(nodiscard)` outside `#if` to `201907L` (`audit-g4/e02.cpp -E`: `int x = X201907L;`) [R]. The `L` comes from no file and no list.
   - `__cplusplus` and `__STDC_VERSION__` are covered: walk probes `n01*` are refused with pieces `X` and `202002L`/`202311L`, so the IL's list holds them [R].
   - Probe `audit-g4/q02_has_attr_pragma.cpp`: p01's shape with `XCAT(X, __has_cpp_attribute(nodiscard))(push_macro("N"))`, run with `-D'X201907L(m)=_Pragma(#m)'`.
     - `cerastes verify --std=c++20`: **verified**, exit 0 [R] (`audit-g4/q02.txt`).
     - g++-16 and clang++-21 with the same `-D`: `f() = 2` [R].
     - It needs a crafted `-D` name, as Audit G3's p02 did. No system tainted name has a `digits+L` tail [I, not grepped].
   - Fix: let the digit-run piece take a trailing `L` (or any identifier characters after the digits).
   - C23's `__has_c_attribute` gives the same `YYYYMML` form. I did not probe it.

3. **should fix: the record, the encoding note and the comments assert the false premise.** Each needs correcting with finding 1 (and the `L` of finding 2):
   - `internal/decisions/0074-ghost-sequences-and-ghost-code.md:407` ("the preprocessor forms an identifier only by pasting tokens").
   - `0074…md:411` ("a digit run counting as a token for `__LINE__`-like numbers").
   - `0074…md:420-421` ("a pp-number with a `.`, `+`, `-` or `'` cannot be pasted onto an identifier").
   - `internal/encoding.md:2394-2401`.
   - `annotation_checks.cpp:1925`, `:1932-1933`, `:2144-2145`.
   - `pp_scan.h:24-25` and `pp_scan.cpp:289-290`.
   - Everything else I checked in the paragraph is accurate:
     - (a)'s own-only sentence; the "first place" (d03 now L7).
     - The `#include`-in-argument correction: gcc-16 refuses `t_incarg.c` ("unterminated argument list"), clang-21 refuses it ("embedding a #include directive within macro arguments is not supported"), and EDG accepts it [R].
     - "Open" (the file re-read; macros missing from the list) [I].
     - "By design" (`#ifdef __CERASTES__`, d04 still verifies) [R].

4. **note: the rest of the briefing's routes are closed as far as I checked.**
   - `%:%:` (`n04_digraph.c`, `-DXYZW=__COUNTER__`): refused at L7 [R]. The fixpoint does not depend on how the paste is spelled.
   - `__VA_OPT__`: the implementer's case `name_paste_va_opt` is refused [R].
   - `__FILE__`, `__DATE__` and `__TIME__` give string literals, and `__func__` is no preprocessing token [I].
   - A `#define` inside an annotation's argument runs at argument collection in every build, so it is no divergence [I].
   - A header included only inside an annotation's argument: EDG accepts it and gcc-16 and clang-21 refuse it [R], so a native build fails.
   - The piece rule for parameters is right [I, from `:1997-2043` and `:2069-2076`]:
     - every occurrence of a parameter in a list is replaced, including operands of `#`, `##` and `__VA_OPT__`;
     - so dropping the parameter names loses no token, because the argument's tokens come from an own file or a reachable list;
     - an object-like list is taken whole;
     - tokens of a macro expanded while another macro's replacement is rescanned are not substituted by the outer macro's parameters.
   - `pp_scan` reads `"x"_Pragma` in C as a string and the identifier `_Pragma` (refused) [R, `pp_scan.cpp:329-380, 413`].

5. **note: what "no corpus change" covers.**
   - The implementer's evidence on disk (`p/run3/regen.log`: 10390 expected, 10390 written, 0 missing) and the rejections diff [R, logs only] cover verify-mode programs.
   - Front-end-only tests with no expected error are "not run" by that tooling (`p/run3/*.log`).
   - My own over-refusal sweep in walk mode found **no** `preprocessor_state_change` [R]:
     - `audit-g4/o01_many_headers.cpp`: 33 libc++ headers including `<format>`, `<ranges>`, `<regex>`, `<thread>`.
     - `o02_many_headers.c`: 29 C/glibc headers including `regex.h`, `link.h`, `sys/socket.h`, `sys/ucontext.h`, `tgmath.h`.
     - The implementer's `heavy.cpp`.
   - Not determined: whether any walk-only test or golden file changes. A `run_tests.py` pass over the front-end tests would settle it.

6. **note: the pp-number pool is redundant for the targets.** `__COUNTER__` and `_Pragma` hold no digit, so an identifier-only pp-number can only matter as a piece of a tainted name with a digit. Today those are `__glibc_macro_warning1` and crafted `-D` names [I]. This is harmless, but it shows the number channel matters only through findings 1 and 2.

## Reproduced [R]
- Frozen g4b hashes, as above.
- The implementer's `attack.py`: copied to `audit-g4/attack.py`, retargeted only in ROOT (the audit worktree) and its output directory. **139 runs, 0 failures** (`audit-g4/attack.txt`).
- Every Audit G3 probe, verify mode (`audit-g4/g3rerun.txt`):
  - p01 (c23, c++20): refused at L9.
  - p02 with `-DXYZW=__COUNTER__` (c23, c++20): refused at L7.
  - p03 (c23): refused at L8.
- Audit G3's walk probes (`walk-rerun.txt`):
  - w01: refused at L2, L3 and L4.
  - w02: refused at L3, in both modes.
- Every Audit G2 probe, verify mode (`audit-g4/g2rerun.txt`):
  - d01 and d01b (both modes): refused at L6/L7 and L7/L10.
  - d02 (both modes) and d02b: refused at L7 and L10.
  - d03 c23: refused at **L7** (first use, as designed now).
  - d03 c++20 and d03b: EDG error (`COUNTER__` undefined).
  - d07 (both modes): refused at L1.
  - d06: EDG error.
  - d05: catastrophic error (`/dev/stdin`).
  - d04: verified (by design).
- New: q01 and q02 verified, with their native results; e02 and e05 `-E`; the n01, n01b and n04 walk refusals; the o01, o02 and heavy over-refusal sweep.

## Not reproduced
- I did not run regen_vpr, vprdiff, rejections.py, rejtexts.py, the self-test or the differential fuzz (`fuzz_names.py` included). I read only the logs.
- I did not build q01 natively in C++ (C linkage of `main_f.c`). The C build suffices.
- I did not probe the variants of finding 1 (`1._Pragma`, `1e+__COUNTER__`, the re-paste of a re-lexed piece) or C23's `__has_c_attribute`. A probe of the q01 shape for each would settle them.

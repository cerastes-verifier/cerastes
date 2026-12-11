# Audit G5 (M4.5f3 session 3): fourth re-read of the preprocessor-channel fix, auditor report 8

Snapshot `a4516f2e` (`refs/tmp/f3-s3-snap-g4..refs/tmp/f3-s3-snap-g5 -- src internal`), audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, frozen g5: cerastes 92bae1daa11a, cerastes-fe
1c1e1452bc34, the same as `frozen/g5` [R]. Read-only, about 15 minutes of probing (13:17 to 13:31 EST), verifier runs one at
a time (never 2 at once), nothing left running. Probes, outputs and notes: `build/m4.5f3/s3/audit-g5/` (`v.sh` = verify on g5;
`rerun.sh` = every G2/G3/G4 verify probe; `nat/` = native builds).

[R] = seen in output I produced or read in the code; [I] = inferred.

## Verdict

**Blocking: 1. Should fix: 2. Notes: 6. The class is NOT closed.**

The round-4 closures cover an identifier hidden in a **pp-number**. They do not cover the other kind of token whose text the
re-lex of a paste reads differently: a **C++ raw string literal**. `X ## R"x(") _Pragma(...) ...)x"` is re-lexed as `XR`, an
ordinary string `"x("`, then the `_Pragma` that sat inside the raw string, and it runs. The scan reads the raw string as a
string, so it reports nothing. And when the paste's right operand is `__VA_OPT__(...)`, EDG gives **no #1665 at all**, so the
first closure does not fire either. Result: a C++20 program with no `-D`, no system header but `<cerastes.h>`, and no
`_Pragma` outside a raw string **verifies**, while g++-16 and clang++-21 builds break its `ensures`.

## Findings

1. **blocking: an invalid paste with `__VA_OPT__` re-lexes a raw string literal into live tokens. No #1665 is issued and the scan
   does not see it.**
   - Program `audit-g5/s02_vaopt_raw_pragma.cpp` (C++20):
     ```cpp
     #include <cerastes.h>
     #define F(...) X ## __VA_OPT__(R"x(") _Pragma("push_macro(\"N\")") ) Q ")x")
     #define G(...) X ## __VA_OPT__(R"x(") _Pragma("pop_macro(\"N\")") ) Q ")x")
     #define XR EAT(
     #define Q EAT(
     #define EAT(...)
     #define N 1
     int f()
         CERASTES_ENSURES(r, r == 1)
     {
         CERASTES_GHOST(int g = (0 F(1)));
     #undef N
     #define N 2
         CERASTES_GHOST(int h = (0 G(1)));
         return N;
     }
     ```
     - `cerastes verify --std=c++20` (g5): **verified**, exit 0, no diagnostic at all [R] (`audit-g5/s02.txt`).
     - g++-16 and clang++-21 `-std=c++20` with `main_f.cpp`: `f() = 2` [R] (`audit-g5/nat.txt`).
   - How it works:
     - The re-lexed text is `XR "x(" ) _Pragma(...) ) Q ")x"`.
     - `XR` → `EAT(` swallows `"x("`. `Q` → `EAT(` swallows `")x"` and one source `)`.
     - The ghost initializer becomes `(0)`, and the `_Pragma` runs.
     - `-E` of the file-scope twin `e06_raw_relex_balanced.cpp` ends with `int r = 1;` [R].
   - Walk mode (`--cerastes_walk`, the default `--diag_error=1665` in effect) accepts e06 with no diagnostic [R].
   - Two causes, both [R]:
     - (a) **EDG issues no #1665 for a paste whose right operand is `__VA_OPT__(...)`.** Evidence:
       - `r03_va_opt_hidden.c`: `X ## __VA_OPT__(1e+_Pragma)` gives no #1665 under the default error setting. Only the scan refuses it, at the `#define`.
       - `e03_raw_relex_vaopt.cpp`: no diagnostic, `r = 1`.
       - The mirror case `__VA_OPT__(X) ## R"..."` does get #1665 (`e07_vaopt_left.cpp`) [R].
       - I did not locate the EDG code path that skips the check [I]. `check_for_invalid_macro_concatenation` is called at four sites, `lexical.c:18146, 18442, 18613, 18827`.
     - (b) **The scan does not read raw-string content as identifiers.** See `pp_scan.cpp` (the raw-prefix branch near `:352`). Through a paste, the content becomes live tokens.
       - The plain-`CAT` form `e08_raw_relex_cat_balanced.cpp` is refused only by EDG's #1665 error.
       - With `--diag_warning=1665`, walk mode accepts e08: two warnings, no `preprocessor_state_change`, and `-E` gives `r = 1` [R].
       - So "the scan does not depend on the error" (record `0074…md:415`) is false for raw strings.
   - C has no raw strings. Whether C23 has a similar quoting asymmetry is not determined: for example the `'` digit separator versus a character literal, `X ## 1'a` re-lexed as `X1` and `'a…`. A probe of that shape under `--diag_warning=1665` would settle it.
   - Fix options (fail closed):
     - (i) Have `pp_scan` report every maximal identifier run inside a raw string's content as an identifier at its own place and as a pool piece. Read UCNs as in identifiers: raw content keeps `_` literally, and the re-lex reads it as a UCN. Apply this to the own files and to macro replacement lists. It over-refuses only raw strings whose text spells a target or a tainted name.
     - (ii) In addition, or instead, have the EDG fork issue #1665 on the `__VA_OPT__` paste path. gcc and clang reject the paste [I, not run on this shape]. Whether upstream EDG has the same gap is not determined (a stock `cpfe` run of `e03` would settle it). If it does, it is an `internal/edg_bugs` candidate.
     - (i) alone closes the scan side. (ii) alone leaves the walk-mode `--diag_warning` case open, which is documented as evidence tooling.
   - Pins:
     - s02 must-fail (verify, c++20).
     - e06 must-fail (walk, default options).
     - e08 must-fail with `--diag_warning=1665` (the scan alone).
     - A `__VA_OPT__` pp-number case: r03, which already passes.
     - A must-pass control: a raw string with harmless content, e.g. `R"x(a b)x"`, in a verified function.

2. **should fix: the record, the encoding note and the comments state closures that finding 1 refutes.**
   - `internal/decisions/0074-ghost-sequences-and-ghost-code.md:411-413`: "#1665 is an error ... so none can lower it". This is true of the diagnostic, but the paste through `__VA_OPT__` raises no diagnostic [R].
   - `0074…md:415`: "so the scan does not depend on the error". False for raw strings [R, e08].
   - `0074…md:430`: "Not an identifier-forming route: ... `__VA_OPT__`". `__VA_OPT__` is the route that bypasses #1665 [R].
   - `0074…md:431-432`: Open item "a text-forming operator of EDG that the checks above do not list would be a route (none is known)". Re-lexing a raw string after a paste is one, and it is now known.
   - `internal/encoding.md:2396-2408` makes the same claims, (i) to (iii) and "What stays open".
   - `annotation_checks.cpp:1925-1929` and `:1935` ("What the fixpoint does not model": raw strings are not listed). Also `pp_scan.h:24-27`.
   - `verify_main.cpp:551-554` is accurate as written. It claims only #1665 [R].
   - Everything else I checked in the paragraph holds:
     - The `__has_*` and `__LINE__` numbers as pieces: q02 refused [R], and G4's n02 is now refused [R].
     - "a diagnostic pragma in a verified file is rejected": `r08_diag_in_header.c`, an own header, is refused at `inc/r08_h.h:1` [R].
     - "the pinned headers hold no diagnostic pragma": a grep of `/usr/include` and `/usr/lib/llvm-*/include/c++/v1` finds none [R]. That these are exactly the pinned directories is [I]: I did not read `CERASTES_TOOL_*_SYS_INCLUDES`.
     - The corpus claims (10390/10390, front-end tests unchanged) [I]: logs only, not rerun.

3. **should fix: the proofs do not exercise the case.**
   - `edg-backend-p/attack.py`'s round-4 cases and the `fuzz_names.py` invalid-paste families all paste with `##` on a pp-number operand.
   - None pastes onto `__VA_OPT__`, and none uses a raw-string operand.
   - The evidence "about 1700 live programs, 0 misses" therefore says nothing about finding 1. Add both families when the fix lands.

4. **note: downgrade routes for #1665, as far as checked.**
   - The driver's allow-list passes only `-I`, `-D`, `-U`, `--std`, `--keep-vpr`, `--timeout`, `--strict-*` and the self-test option. There is no `--diag_*` and no `-isystem` (`verify_main.cpp:150-320`) [R].
   - No later driver option names 1665 (`:528-582`) [R].
   - `in_verified_file` goes by the physical file's canonical path (`il_query.cpp:113-140`). A linemarker or `#pragma GCC system_header` therefore does not exempt a diagnostic pragma [R, code]. I did not probe `system_header` [I].
   - `#line` and linemarkers are rejected in verify (`encode.cpp:38520`, `reject_line_directives_pass`) [R, code].
   - The own-file predicate goes by canonical path in verify mode (`annotation_checks.cpp:1940-1953`, `verify_config.cpp:133`) [R].
   - `#pragma GCC diagnostic` has no `-W` name for 1665 (`error_msg.txt:1747` has no option) [R].
   - `_Pragma("diag_…")` is a written `_Pragma`, which is refused [I].

5. **note: the briefing's other routes.**
   - **`#include` of a macro-formed name** (`XSTR(inc/HNAME)` and `ANGLE` = `<r02_h.h>` with `-I`) is scanned: `r02_include_macro_name.c` is refused at `inc/r02_h.h:1` [R]. The scan follows the IL's file tree, not the `#include` text.
   - **Predefined macro values** are in the IL's list and give pieces: `XCAT(X, __EDG_PTRDIFF_TYPE__)` with `-DXlong(m)=_Pragma(#m)` is refused with pieces `X` and `long` (`r05b_edg_ptrdiff.c`) [R].
     - My `__PTRDIFF_TYPE__` twin `r05` was malformed: it expands to `long int`, so `Xlong` is not followed by `(`. Not determined.
   - **Builtins:**
     - `__FILE__`, `__FILE_NAME__` and `__BASE_FILE__` are written with `process_escapes=TRUE` (`macro.c:6255`) [R].
     - `__TIMESTAMP__` gives a string [I].
     - `__INCLUDE_LEVEL__` and `__has_*` give numbers, which are covered by the digit-led piece rule [R, code].
     - `__is_identifier`, `__building_module` and `__has_warning` exist only in clang mode (`macro.c` near 12625) [R].
     - `__pragma` exists only in Microsoft mode [I].
     - One residual: `__FILE__` writes non-printables raw (`escape_nonprintable=FALSE`). A file name holding a newline can come only from `#line`, which verify rejects [I].
   - **Digraphs:** n04 (`%:%:`) is refused [R].
   - **`#` then `##`:** a stringized operand is an escaped ordinary string, so its re-lex forms no identifier [I]. Stringizing a raw string escapes its quotes [I].

6. **note: over-refusal.**
   - The GNU `, ## __VA_ARGS__` extension still verifies in both modes (`r01_gnu_comma_paste.c` and `.cpp`), so #1665 is not raised for it [R].
   - Walk sweep: G4's `o01_many_headers.cpp` (33 libc++ headers), `o02_many_headers.c` (29 glibc headers) and the implementer's `heavy.cpp` give no `preprocessor_state_change` [R].
   - The new reporting of identifier runs inside pp-numbers is over-approximate only: a digit-led piece is any identifier run. It refuses only spellings of targets or tainted names [I].

## Reproduced [R]
- The frozen g5 hashes.
- The implementer's `attack.py`, retargeted in ROOT and the output directory only (`audit-g5/attack.py`): **155 runs, 0 failures** (`audit-g5/attack.txt`).
- Every Audit G2, G3 and G4 verify probe on g5 (`audit-g5/rerun-verify.txt`):
  - d01 and d01b (both modes): refused at L6 and L7.
  - d02 (both modes) and d02b: refused at L7.
  - d03 c23: refused at L7. d03 c++20 and d03b: EDG error #20 (`COUNTER__` undefined).
  - d07 (both modes): refused at L1.
  - d06: EDG #2450. d05: catastrophic #1697. d04: verified (by design).
  - p01 (both modes): refused at L9. p02 (both modes): refused at L7. p03: refused at L8.
  - q01 (c23, c++20) and q01cpp: EDG `error #1665-D` at L10.
  - q02: refused at L9.
- Walk reruns (`audit-g5/walk-rerun.txt`):
  - w01 (both modes): L2, L3 and L4. w02 (both modes): L3.
  - n01, n01b, n04: refused. n02 is now refused (it was not in G4).
  - n03: two #1665 errors.
  - o01, o02 and heavy: clean.
- New probes:
  - r01, r02, r03, r05b and r08 as above.
  - e02, e03, e06, e07 and e08 (`-E` and walk).
  - **s02 verified, with native `f() = 2` (gcc and clang)**.
  - s01, s01a, s01d and s01s: earlier attempts at s02. They were rejected only by unrelated encoder or EDG rules: sizeof of an array, eok_noexcept, a string-literal element, and #1847. None was rejected by the scan [R].

## Not reproduced
- I did not run the implementer's `fe_diff.py`, `regen_vpr.py`, `vprdiff.py`, `rejections.py` or `rejtexts.py`, the self-test, or the differential fuzz. I read only the report.
- I did not run gcc or clang on the `__VA_OPT__` raw-string paste with `__CERASTES__`-style expansion. Whether they diagnose it is [I]. It does not matter for s02, because the ghost is empty natively.
- Not determined:
  - The EDG code path that skips #1665 for `__VA_OPT__`, and whether stock upstream behaves the same. Running `cpfe -E` on `e03` would settle it.
  - A C23 quoting asymmetry (the `'` digit separator).
  - The `__PTRDIFF_TYPE__` (`long int`) piece.

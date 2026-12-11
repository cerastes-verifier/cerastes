# Audit G6 (M4.5f3 session 3): fifth re-read of the preprocessor-channel fix, auditor report 9

Snapshot `4afdb1e9` (`refs/tmp/f3-s3-snap-g5..refs/tmp/f3-s3-snap-g6 -- src internal`), audit worktree `.../m4.5f3-audit`, frozen g6:
cerastes 3212ec2f6f04, cerastes-fe 197db21108ba, the same as `frozen/g6` [R]. Read-only, 14:02 to about 14:32 EST. At most one verifier
ran at a time, and nothing is left running [R, `ps`]. Probes and outputs are in `build/m4.5f3/s3/audit-g6/`: `v.sh` runs verify on g6,
`rerun.sh` reruns every G2 to G5 probe, `fe-E.txt` holds the `-E` evidence, and `nat/` and `nat.txt` hold the native runs.

[R] = I saw it in output I produced or in code I read. [I] = inferred.

## Verdict

**Blocking: 1. Should fix: 1. Notes: 4. The class is NOT closed.** A small fail-closed change closes the blocking finding (F1 below).

Round 5 closes the raw-string route and the `## __VA_OPT__` / `## __VA_ARGS__` routes. It leaves two premises that are false [R]:

- **EDG skips more pastes than the record says.** `copy_done` records a paste only when `prev_sect_len != 0` (`macro.c:8262-8264`). An
  empty argument in the middle of a chain sets `prev_sect_len` to 0. So `a ## b ## c` with `b` empty joins `a` and `c` with no #1665
  record. This is reachable with any user-written three-operand paste macro, and no variadic parameter is needed.
- **A character literal is lexed again differently.** After a pp-number the literal's opening `'` becomes a digit separator
  (C++14 and later, C23). `0x1'a _Pragma(...) Q \'x'` lexes again as `0x1'a`, then a live `_Pragma`.

Together they give a C23 and a C++20 program that verifies, while gcc and clang builds break its `ensures`.

## Findings (ranked by reachability)

1. **blocking (reachable from plain user code, both languages): an empty middle operand turns off the paste check, and a character
   literal after a pp-number is lexed again with its content live.**
   - Program `audit-g6/x01_char_sep_relex.c` (`.cpp` is the same text):
     ```c
     #include <cerastes.h>
     #define CAT3(a,b,c) a ## b ## c
     #define F CAT3(0x1, , 'a _Pragma("push_macro(\"N\")") Q \'x') )
     #define G CAT3(0x1, , 'a _Pragma("pop_macro(\"N\")") Q \'x') )
     #define Q EAT(
     #define EAT(...)
     #define N 1
     int f(void)
         CERASTES_ENSURES(r, r == 1)
     {
         CERASTES_GHOST(int g = (F));
     #undef N
     #define N 2
         CERASTES_GHOST(int h = (G));
         return N;
     }
     ```
   - Results:
     - `cerastes verify --std=c23` and `--std=c++20` on g6: **verified**, exit 0, no diagnostic [R] (`audit-g6/x01.txt`).
     - Native builds with `main_f.c`/`main_f.cpp`: **`f() = 2`** under gcc-16 -std=c23, clang-21 -std=c23, g++-16 -std=c++20 and
       clang++-21 -std=c++20 [R] (`audit-g6/nat.txt`).
     - The file-scope twin `x01e.c` under `-E` gives `int r = 1;` in both modes, because the pop ran [R].
     - `--cerastes_walk` with default options accepts `x01e.c` with no diagnostic, exit 0 [R].
   - Cause (a), an unrecorded paste [R]:
     - `t01_empty_middle.c` with `--diag_warning=1665 -E`: `CAT(X, 1e+y)` warns. `CAT3(X, , 1e+y)` gives `X1e+y` with **no** warning.
       `CAT3(0x1, , 'a b')` and `#define P(a,b) a ## b ## 'a b'` with `P(0x1, )` give no warning either.
     - In code: the empty `b` sets `prev_sect_len = 0` (`macro.c:8277`), so the record test at `:8262-8264` fails for `c`.
     - The record's sentence "only when both operands are text and, in GNU mode, the right one is not a variadic argument"
       (`0074…md`, item 18 paragraph) leaves out the `prev_sect_len != 0` condition.
     - The scan's unchecked-paste rule (`pp_scan.cpp`, `was_after_paste` and the name test) looks only at `__VA_OPT__`, `__VA_ARGS__`
       and named variadic parameters. It does not look at an ordinary parameter, which can be empty.
   - Cause (b), the character literal is read differently [R]:
     - The scan treats a character literal as holding no identifier.
     - Through a paste, the `'` that opened the literal becomes the digit separator of `0x1'a`, so the content is live tokens.
     - `pp_scan.cpp`'s header and `annotation_checks.cpp`'s fixpoint comment say the opposite: an ordinary literal "opens and closes at
       the same quotes when lexed again: reasoned, not proved". So does the record. This program refutes it.
     - A prefixed character literal (`0x1 ## u8'a…'`, which lexes again as `0x1u8'a`) is the same route [I].
   - Cause (b) also defeats the scan alone when the paste is checked [R]:
     - `x02e_checked.c` (`CAT(0x1, 'a _Pragma(...) …')`) is refused under the default options by EDG's #1665 error only.
     - With `--diag_warning=1665`, walk mode accepts it (two warnings, no `preprocessor_state_change`), and `-E` gives `int r = 1;`.
     - So "the scan does not depend on that error" is false for character literals. This is the same shape as G5's e08 for raw strings.
   - **Fail-closed fixes, both small:**
     - **F1 (recommended, closes (b) on every paste path, checked or not):** in `read_identifiers`, treat a character literal like a raw
       string. Call `report_runs` over the content between the quotes, in the own files and in replacement lists alike (same reader).
       It over-refuses only character literals whose text spells `_Pragma`, `__COUNTER__` or a tainted name [I]. It adds pool pieces,
       which is still over-approximate.
     - **F2 (closes (a)):** refuse a `##` whose *left* operand is an ordinary parameter that a `##` also precedes (`## p ##`). An empty
       middle operand is the only way `prev_sect_len` becomes 0, since paste operands are not macro-expanded [I from the code]. Report it
       with the same machinery as the variadic case, at the token in an own file and in reachable foreign macros.
       - Over-refusal: every three-operand paste macro, whatever its arguments.
       - `/usr/include` and libc++ were not grepped for `## p ##` (not determined). The corpus effect needs the implementer's `regen`.
     - F1 alone closes this program. F2 alone also closes it in verify, but leaves walk mode with `--diag_warning=1665` open.
   - Pins:
     - x01 c23 and c++20: must-fail (verify).
     - x01e: must-fail (walk, default options).
     - x02e: must-fail with `--diag_warning=1665` (the scan alone).
     - A must-pass control: a harmless character literal after a three-operand paste, e.g. `CAT3(0x1, , 'a')` in a verified function.
       It verifies only if F2 is not taken.
   - The implementer's attack script and fuzzers have no empty-middle paste family and no character-literal operand
     (`edg-backend-p5-report-1.md` item 4 lists `CAT`, `__VA_OPT__`, `__VA_ARGS__` and named variadic forms only) [R, report]. Add both
     families when the fix lands.

2. **should fix: the record paragraph, `encoding.md` and the code comments state claims that finding 1 refutes.** All [R], against
   `0074-ghost-sequences-and-ghost-code.md` near line 410-445 as filed:
   - "it records a paste ... only when both operands are text and, in GNU mode, the right one is not a variadic argument ... so no
     diagnostic covers a paste whose right operand is `__VA_OPT__(...)`, `__VA_ARGS__` or a named variadic parameter". The list is
     incomplete: an empty middle operand is a fourth unchecked shape (t01).
   - "an ordinary string or character literal opens and closes at the same quotes when lexed again, which is reasoned, not proved".
     False for a character literal after a pp-number (x01).
   - "Four closures ... which covers the pastes the front end does check" holds. But "so a `_Pragma` or `__COUNTER__` hidden in either is
     a written one and is refused wherever the front end's diagnostic is absent or lowered" lists pp-numbers and raw strings, not
     character literals. x02e is the counter-example.
   - Open list: "a lexeme kind this list lacks would be a route (none known: ordinary literals, comments and header names cannot be
     re-split by a paste, [I])". Character literals are now known. The rest of the sentence held under my probes:
     - **Ordinary strings:** `C3(R, , "x(" ( a )x" N M \" ")` and the `u8R` and `CAT` forms do not re-split, because `N M` stay
       unexpanded under `-E` (t05) [R].
     - **Comments:** `C3(/, , *) a "*/ N M "z"` does not re-split either, because `N M` stay unexpanded (t03) [R].
     - Header names: not probed [I].
   - The same claims appear in `annotation_checks.cpp`, in the "What the fixpoint and the reader do not model" block, and in
     `pp_scan.cpp`'s header bullet "(an ordinary literal has no such asymmetry ...)" and `pp_scan.h`. `internal/encoding.md` was not
     re-read line by line; it is said to mirror the record [I].

3. **note: the GNU comma form, the briefing's abuse cases [R].**
   - With empty arguments: `#define F(...) 0x1, ## __VA_ARGS__'a _Pragma(...) Q \'x') )` and `F()` (t02).
     - EDG deletes the comma, and `-E` prints `0x1'a _Pragma(...) Q \'x'`.
     - But `Q` stays unexpanded and `int r = 2;`. The juxtaposed sections are not lexed again (no paste record), so there is no
       re-split.
   - A comma that is a macro (`COMMA ## __VA_ARGS__`) is refused by the scan, because the token before `##` is not `,`. This
     over-refusal is fail-closed [I from the code: `was_paste_after_comma` is set only for a literal `,`].
   - The r01 GNU comma twins still verify in both modes [R].

4. **note: the other lexeme kinds the briefing named.**
   - **User-defined literal suffix `"x"_Pragma`:** a paste that lexes it again keeps it one token (`X"x"_Pragma` is `X` and the
     literal), so there is no live `_Pragma` [I]. Whether the scan reads a ud-suffix as an identifier, which would over-refuse, is not
     determined. A verify of `int operator""_Pragma(...)` would settle it.
   - **`<:` digraph:** pasting `<` and `:` forms a valid token, not an identifier [I].
   - **Header names:** not probed. A header name is recognized only in `#include` context, which a paste does not create [I].
   - **Stringize-then-paste (`X ## #y`):** the stringized operand is an escaped ordinary string, and t05 shows that ordinary strings do
     not re-split [I/R].
   - **`--no_check_concatenations`:** EDG's `check_concatenations` defaults to FALSE (`lang_feat.h:2477`) and is set TRUE in strict and
     GNU modes when the option is not given (`cmd_line.c:4934-4939, 5392-5396`) [R]. The option is listed in
     `src/driver/edg_options.inc:328-329`. Whether that file is an allow-list or a deny-list for `cerastes verify` was not determined.
     G5 note 4 read the driver allow-list as passing no `--diag_*` [I here]. One run of `cerastes verify --no_check_concatenations` on
     x02e would settle it.

5. **note: over-refusal.** The briefing's must-pass programs behave as intended [R]:
   - d04 and the r01 GNU comma twins verify (c23 and c++20).
   - No pinned header holds a non-comma paste onto `__VA_ARGS__` or `__VA_OPT__`. My grep of `/usr/include`, libc++ v1 and clang 21's
     include directory, for `##` onto either with something other than `,` before it, found nothing [R].
   - I did not rerun the walk sweep (o01, o02, heavy) or the corpus regen.

6. **note: the implementer's report.**
   - `macro.c:8262-8272` is quoted accurately. The reading "only when both sections are text ... and not a variadic argument" drops
     `src_loc - src_loc_before_copy != 0 && prev_sect_len != 0`, and the second condition is finding 1 (a) [R].
   - "Not a hole, [I]: ... every identifier character of every literal that a failed paste can re-split is now read" is false for
     character literals [R, x01].

## Reproduced [R]
- The frozen g6 hashes (`build/` of the audit worktree and `frozen/g6/`, `sha256sum`).
- Every G2, G3, G4 and G5 verify probe on g6 (`audit-g6/rerun-verify.txt`, 31 runs), all as the implementer's proofs table says:
  - Refused with the same tags and lines: d01 and d01b (both modes), d02 (both modes), d02b, d03 c23, d07 (both modes), p01 (both
    modes), p02 (both modes), p03, q02, r02 at `inc/r02_h.h:1`, and r05b.
  - Stopped by an EDG error: q01 (c23, c++20) and q01cpp with #1665, d03 c++20 with #20, d06 with #2450, d05 with #1697, and r03
    with #161.
  - d03b stops at EDG, the first line being #223.
  - r08: refused at `inc/r08_h.h:1` with `diagnostic_pragma_in_verify`, after the #1665 warning, as on g5.
  - **G5's s02 is now refused** at L6 with "a paste whose right operand is __VA_OPT__".
  - Must-pass: d04 and both r01 twins **verified**.
- The new probes x01 (verify, both modes; native, four compilers), x01e and x02e (walk and `-E`), and t01 to t05 (`-E`).

## Not reproduced
- The walk reruns of w01, w02, n01 to n04, o01, o02, heavy, e06 and e08. The implementer's attack script (122 cases) and fuzzers.
  `regen`, `vprdiff`, `fe_diff`, the self-test and the corpus counts. I read these only in the report, inside the 30-minute box.
- Not determined:
  - Whether pinned headers hold a `## p ##` chain (for F2's cost).
  - Whether the scan reads a ud-suffix.
  - Whether `--no_check_concatenations` passes the verify driver.
  - Whether a stock upstream `cpfe` has the same `prev_sect_len` gap. That is [I], since `macro.c` is shared, and an
    `internal/edg_bugs` candidate together with the `__VA_OPT__` one.

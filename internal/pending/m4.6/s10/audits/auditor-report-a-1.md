# auditor-a report 1 (M4.6 session 10): question 667's rule `config_macro_read`, snapshot 8c876f40 (c3), and the planned c4 narrowing

Marks: [R] read in code or produced by a command this session; [I] inferred. `S` = build/m4.6/s10 of the worktree, `A` = $S/audit-a,
`P` = /tmp/claude-1000/s/010937932428/scratchpad (every probe file and the runner `P/bin/run.sh` are there; nothing was written in the
repository). Probes ran on `$S/frozen/c3/cerastes` (same sha256 as `$A/build/cerastes` [R]) with `--cerastes_verify_selftest=silicon_timeout`
(REACHED-VIPER = the driver's "Silicon did not finish within 0 seconds", i.e. the gate let the program through). Natives: gcc-16 and
clang-21, `-std=c23 -I $A/include`. Verifier runs used: 3 of 3 (c05 and c03 on c3, n11 on c4). No process of mine is left [R: ps].
Wall clock 20:29Z to 20:47Z. Advisor never called.

## VERDICT: BLOCKING (3 items). The planned c4 narrowing is unsound: withdraw it.

## 0. The priority job (the orchestrator's mid-task message): a formed `linux`/`unix` that is read with no record rooted in a verified file

**Found, two shapes. The narrowing is off.** Both are refused on c3 by route (b) ALONE (one error, the "can be formed" one; no route (c)
error at any line) and are accepted by the frozen c4.

Shape 1, `defined` applied to a formed name (nothing is expanded, so no record exists at all). `P/n/n11_defined_paste_final.c`:

    #include <cerastes.h>
    #define D(a, b) defined(a ## b)
    #if D(li, nux)
    #define SEEN 1
    #else
    #define SEEN 0
    #endif
    int f(void)
        CERASTES_ENSURES(r, r == 1)
    {
      return SEEN;
    }

- c3: `rejected cerastes-config_macro_read @ L3`, one error: `the macro "linux" can be formed here by token pasting from the
  identifiers "li", "nux"` [R].
- **c4 (`$S/frozen/c4/cerastes verify`, full run): `verified (1 function; ...)`, exit 0** [R].
- gcc-16 and clang-21 `-std=c23`: compile with 0 errors; `-E` shows `return 0;` [R]. So c4 proves `f() == 1` of a program whose built
  `f` returns 0. (gcc warns `-Wexpansion-to-defined` only under `-Wextra`; clang-21 `-Wall -Wextra` is silent [R].)
- Same with `defined a ## b` (`P/n/n02_...`) and in `--std=c++20` on c4 (`P/n/n01_...`, pinned by `static_assert(SEEN == 1)`:
  reaches Viper) [R]. `unix` is the same shape [I].
- The argument's premise "a formed identifier is a read only when it is then expanded" is false: `defined(<formed name>)` reads
  whether the macro is defined and expands nothing.

Shape 2, formed and expanded, but the record is rooted in a system file's own `#if` line (exempt from route (c), and from item 4's
channel, which exempts `#if`/`#elif` lines of protected files: macro_channel.cpp:590, 679). `P/n/n08_posix_paste_body.c`:

    #define _POSIX_C_SOURCE li ## nux
    #include <limits.h>
    #include <cerastes.h>
    #ifdef SSIZE_MAX
    #define SEEN 1
    #else
    #define SEEN 0
    #endif
    static_assert(SEEN == 1, "cerastes: features.h read _POSIX_C_SOURCE as 1");
    int f(void)
        CERASTES_ENSURES(r, r == 1)
    {
      return SEEN;
    }

- glibc's `<features.h>` evaluates `_POSIX_C_SOURCE` in its own `#if` lines; under cerastes the body forms `linux` = 1, natively
  `linux` is no macro and reads as 0.
- c3: one error, route (b), at L1 (`"li", "nux"`); no route (c) error, no channel error [R]. **c4: REACHED-VIPER** (C23 and C++20) [R].
  Base: REACHED-VIPER, and with `#define _POSIX_C_SOURCE 0` the same `static_assert` fails in the front end (control,
  `P/p/c02_posix0.c`) [R]. gcc-16 and clang-21: SEEN is 0 (the pin fails) [R]. Without the pin line the program is the same
  divergence as shape 1 [I].
- The premise "every expansion from the program's text leaves an expansion record rooted there" is false for a macro of the program
  that a system header's `#if` expands.

Where route (c) does hold (two errors on c3, the second "the macro X written here expands to the macro linux" at the invocation's
line) [R, `P/n/n03..n06, n10`]: `#if CAT(li, nux)`; `CAT(li, nux)` in code; glibc's `__CONCAT(li, nux)` from own text;
`__VA_OPT__(li ## nux)`; an annotation argument (`CERASTES_ENSURES(r, r == CAT(li, nux))`, rooted at the annotation macro).
`#pragma pack(CAT(li, nux))` is expanded by the front end (the struct is then refused as packed, unsupported) [R, `P/n/n09`];
`#include` operands: not probed with a formed name.

What a sound narrowing would have to keep refused (suggestions, [I], not designs): (1) `defined` in a replacement list that a
verified file or the command line writes (or: a formed target under `defined`); (2) a record of a listed macro that has a
program-defined macro among its ancestors, wherever its root is (that closes shape 2 for names cerastes defines, by records);
then `linux`/`unix` could leave the pool. Or keep the targets and cut the false positives at their cause (which reachable macro
supplies the paste for one-letter identifiers: not looked at).

## 1. Blocking items

**B1 (c3 as frozen; briefing item 4b).** A command-line macro whose replacement list FORMS a listed name (a `##`, or a system
pasting macro such as glibc's `__CONCAT`) is not refused, and a system header's own `#if` that reads the macro by value expands it
where no route looks. The c3 rule refuses only a body that HOLDS a listed or tainted name (annotation_checks.cpp:2752-2778); route
(b)'s pool takes a command-line macro's body only when its name is reachable from own text (2872 ff.), and here only the system
header names it. Program `P/p/c03_curses.c`, run with `-D'NCURSES_WIDECHAR=__ED ## G__'`:

    #include <curses.h>
    #include <cerastes.h>
    #ifdef CCHARW_MAX
    #define SEEN 1
    #else
    #define SEEN 0
    #endif
    int f(void)
        CERASTES_ENSURES(r, r == 1)
    {
      return SEEN;
    }

- **c3, full run: `verified (1 function; ...)`, exit 0** [R]. (`/usr/include/curses.h:264` `#if NCURSES_WIDECHAR`; `__EDG__` is 1.)
- gcc-16 and clang-21 with the same `-D`: 0 errors, `-E` shows `return 0;` [R].
- `-DNCURSES_WIDECHAR=__EDG__` is refused with no position (the c3 rule works for the named form) [R].
  `-D'NCURSES_WIDECHAR=__CONCAT(__ED,G__)'` also reaches Viper with the wide branch pinned (`P/p/c05_curses_pinned.c`) [R]: refusing
  `##` in a body is not enough; every command-line macro's body has to be a root of the formed-name pool (no position) [I].
  Also reaches Viper unused: `-D'X=__ED ## G__'`, `-D'X(a,b)=a##b'` [R].
- Headers that read a non-reserved macro by value in `#if` on this machine: curses.h (`NCURSES_WIDECHAR`, `NCURSES_OPAQUE`),
  wasm-rt.h, node/openssl/llvm trees [R: grep of /usr/include]; glibc itself reads almost only reserved names (item 2 refuses those).
- The record (0011:180) and the page (verifying.adoc:1424, "or could form one by pasting tokens together") do not say this is open.

**B2 (the planned c4).** Section 0: `n11_defined_paste_final.c` is `verified` on c4; `n08_posix_paste_body.c` reaches Viper on c4.
On c3 both are refused. The record's amended text (route (b) excludes `linux` and `unix`, with the argument) must not land.

**B3 (the list and the record against the session's own evidence; briefing items 6 and 9).** Public, non-reserved names differ at
the DEFAULT flags between cerastes (= clang's headers) and gcc-16, are on no list, and fall under no stated residual: the record
calls the tail "reserved implementation names ... which a program reads only against the standard's reservation" (0011:215) and
says the standard's macros agree in every build (0011:188; page 1445). From `$S/667/evidence/four.c23.ext.json` [R]: 79 names
gcc-16 defines and cerastes and clang-21 do not (`FLT_SNAN`, `DBL_SNAN`, `LDBL_SNAN`, `FLT_IS_IEC_60559`, `DBL_IS_IEC_60559`,
`LDBL_IS_IEC_60559`, `DEC_EVAL_METHOD`, 24 `DEC32_*`/`DEC64_*`/`DEC128_*`, `DEC_INFINITY`, `DEC_NAN`, and 46 `<math.h>`/`<tgmath.h>`
C23 macros `acospi` ... `ufromfpx`), 2 the other way (`static_assert`, `thread_local` as macros); C++ (`four.c++20.ext.json`): 30
names (`timeradd`, `ITIMER_*`, `isascii`, `toascii`, `NL_SETD`, ...). Programs `P/l/l01..l05` (`#include <float.h>`, `#ifdef
DBL_SNAN`, `return SEEN` with `ensures r == 0`): c3 REACHED-VIPER with the front end pinned to SEEN == 0; gcc-16 `-E`: `return 1;`
(clang-21: 0) [R]. `#ifdef static_assert` after `<assert.h>`: cerastes 1, gcc-16 0 [R]. Closable by listing the exact names or
by stating the class in the record and the page (which of the two is the owner's: question 672 (ii) covered F and G only). The
glibc ones are "indirect" in the record's sense (a system `#if` on `__GNUC_PREREQ`), but the record's examples are all
flag-dependent; `<float.h>`'s are another class (gcc's own header against clang's).

## 2. Should fix

- S1. No test pins the two shapes of section 0 or B1 (invariant 2 for route (b) as the ONLY catch): add `defined(a ## b)` with a
  name cerastes leaves undefined (c3 refuses `D(__OPTI, MIZE__)` by route (b) only [R, `P/q/q04`]) and with `linux`; a program macro
  with a pasting body read by a system `#if` (n08); the command-line pasting body. A mutant that drops a name from route (b)
  survives today; that is how the narrowing got through.
- S2. Pre-existing, not this diff, same principle: a lone carriage return is a blank for the front end and for the scan
  (pp_scan.cpp `is_blank`), and a line end for gcc and clang. `P/p/b01_cr_comment_assert0.c` (`// c<CR>static_assert(0, "...");`):
  c3 and base REACHED-VIPER; gcc-16 and clang-21: "static assertion failed" [R]. So `int x = 1; // c<CR> x = 0;` is one statement
  for cerastes and two for the build [I]. Refuse a lone CR in a verified file (0011:116 already notes it for protected files only).
- S3. `scripts/rejections.py` drops position-less refusals (the differential's observation): the 4 command-line tests have no row
  there; their verdicts rest on `run_tests.py` only.
- S4. `cerastes verify --help` lists `-U<name>` (verify_main.cpp:67) though verify mode refuses every `-U` (edg_args.cpp) [R];
  pre-existing.
- S5. Group A's clause "cerastes defines it, and an ordinary build may not" is false for `__STDC_UTF_16__`/`__STDC_UTF_32__` in
  C++ (the planned move to B is right).

## 3. The briefing's items

1. **Operand exemption: holds** [R, `P/p/a*`, `b*`]. `%:define`, `#  define`, `/**/ # /* c */ undef /* d */ N`, `\v#define`: operands.
   `#define X __ED\<nl>G__`: read, refused; `#define __OPTI\<nl>MIZE__ 1`: operand, accepted. `#undef A B`: B refused (the front
   end only warns #14). `#define X Y __EDG__`: refused. `#define __OPTIMIZE__(x) x` and a use: use refused. A `#define` in a skipped
   group then `#ifdef`: refused. `#define N 1` then `#ifdef N`: refused (fail closed, as recorded). `#undef FLT_EVAL_METHOD`: accepted.
   `int g; /*<nl>*/ #define N` (no directive): the front end errors. `#\u0064efine N`: front end error #11. `#define (N)`: error
   #40. `#define define __EDG__`, `#define N N`: refused. A directive inside a macro's arguments IS executed by the front end
   (`sizeof(XSTR(<nl>#define __OPTIMIZE__ 1<nl>)) == 1` holds [R, b04-b06]), so the operand is a write there too. The two readings
   of an unterminated literal are intersected for operands (pp_scan.cpp:929-942) [R]. Defining a predefined listed name is refused
   elsewhere: `__EDG__` front end #46; `linux`, `__GNUC__` `annotation_macro_changed` [R].
2. **Direct reads:** UCN `\u005f_EDG__` refused; `$__GNUC__` is one identifier for the front end and the scan alike (sizeof 10) [R];
   a name in a user header refused at the header's line [R, q01]; raw string, character literal, pp-number, `#pragma`, splices:
   the session's tests (read, not re-run). `#include XSTR(__EDG__.h)`: front end error (1.h). No `-include`-like option exists:
   verify_main.cpp refuses every option but `-I -D --std --keep-vpr --timeout --strict-*` [R, :311]. The one divergence found is S2.
3. **Route (a):** the IL keeps one macro record per `#define` and per `#undef`, with its text, so a definition later undefined
   still taints [R: `cerastes-fe --il_display` on `P/p/m01.c`, four records]. A tainted name in a skipped group refused [R, q03];
   chains `-DX=Y -DY=Z -DZ=__GNUC_PREREQ(4,0)` refused three times once `<stdio.h>` defines it, accepted when no header defines
   `__GNUC_PREREQ` (correct: then it is no macro) [R]. Not probed: a macro defined differently in two system headers (code: every
   definition counts, annotation_checks.cpp:2183-2203 [R]).
4. **Route (b):** as section 0 and q04; three levels and `__VA_OPT__` are the session's tests.
4b. B1. Item 2's refusals: `-D__OPTIMIZE__`, `-D_FORTIFY_SOURCE=2` (reserved), every `-U`; `-Dlinux=2` `annotation_macro_changed` [R].
   `-DX=\u005f_EDG__`, `-DX=defined(__OPTIMIZE__)`, `-DX=__has_builtin(...)`, `-DNDEBUG=__EDG__` refused with no position [R].
5. **Route (c):** predicate `seq_in_verified_file` = not a system file by path, library and vlibc files verified
   (il_query.cpp:124-150, verify_config.cpp:155-180) [R code]; library and vlibc-source files not probed. **The gap between the two
   rules is section 0's shape 2 and B1**: a program macro expanded in a protected file's `#if` line is exempt from both; it is
   closed only where a text route sees the listed name (held: direct or command line; tainted: route (a); formed from own text:
   route (b)), and open for a command-line body that forms it.
6. B3. The 106 names: A 22, B 44, C 4, D 25, E 11, sorted, no duplicate [R: count over config_macros.cpp].
7. **The gate: no bypass found** [R code]: `verify_encode` (encode.cpp:45069-45200) is the only producer of `cfg.out.vpr`; the
   check is at 45117, after the encoder and the channel check, before `vir::check_program`; back_end.cpp calls it only when nothing
   was reported; `--keep-vpr` on a refused program writes no file [R, q08]; the hook goes the same way. An inconsistent record tree
   sets `internal_inconsistency` (macro_channel.cpp:1113-1117), exit 3 [R code, not provoked]. An unreadable file or an
   unterminated raw string reports `preprocessor_scan_incomplete` (an error) [R code].
8. The differential (`$S/edg-backend-base-report-2.md`) read: vpr identical, rejections only added, and its STOP (5 tests, `unix`
   from `u n i x`). Not redone.
9. Record and page against the code: B1 (0011:180, page 1424), B3 (0011:188, 215; page 1445-1448). The rest of the sub-item agrees
   with what I read and probed.
**Harness:** `rejected <tag> @ none` (run_tests.py:283-289, 374-376, 574-576, 1697-1716): matches exactly one error with no file and
no line and the same tag; an unnamed position-less error stays "unexpected"; the three new unit tests pass (`python3 -B
scripts/test_run_tests.py <the three>`: OK) [R]. No vacuous pass found.

## 4. Not checked
macOS (nothing measured); native C++ compilers for the counterexamples (C++20 was run on cerastes only); library_fixture,
vlibc-source and system_fixture files (code read only); the full `test_run_tests.py`, `check.sh`, the doc build; the reader beyond
the probes above (no fuzz); a record root with no position; the include-depth cap; why one-letter identifiers reach a paste.

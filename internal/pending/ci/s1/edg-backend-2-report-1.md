# edg-backend-2, report 1: Audit F's F1 to F4 closed

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Final binary sha `89553b15...` (cerastes-fe `ac551073...`),
copy in `build/ci/s1/edg-backend-2/binf4/`; F1 to F3 alone: `1096ce9c...`, `binf13/`. [R] = run or read by me,
[I] = inferred. No counsel call. Nothing committed.

## Result
- F1 to F4 closed: all 16 audit probes are refused (exit 2) in c23 and c++20 on the final binary [R].
- No existing test (in HEAD) differs from the baseline [R].
- F4's cost is above ten percent on the smallest front-end run (+33%, +45 ms); +4 to +11% on the large ones.

## F1 to F3: a condition reaches a paste only as a checked `n ## S`
- `annotation_checks.cpp`: new `checked_pastes_only` (called by `system_constant`, all three shapes): every reached
  definition with a paste passes `pp_suffix_paste`, and every raw occurrence of such a macro's name in a reached list is
  a recorded use `M(n)` with `known_constant_macro(M, n)`. `system_constant_maker` takes the line's number: `NAME` is a
  known constant macro for it and reaches no other pasting macro. `refused_paste` takes the numbers. `PpMacro` has
  `number_uses`.
- `pp_scan.{h,cpp}`: `PpNumbered {name, number}` for `PpCondition::numbered`, `PpNumberUse` (with the number's text) for
  `PpHazards::number_calls`; `plain_number_call` gives the text.
- The old `text_paste` and `joins_parameters` tests are kept; both are now implied.
- Built to the rule as written; nothing widened.
- Newly refused (fail closed): `W(M(n))`; a wrapper maker (`UINT64_C(c) __UINT64_C(c)`); `UINT64_C(5u)` on a line; a
  reached list that writes a constant macro's name anywhere else (bare, as a parameter, in a string).
- `pp_paste_system_constant_use_ok.c`: the tests agent had already added lines; every line of the audit-time version is
  still there and the file verifies in both modes [R: diff against cuts/part-f-for-audit.patch]. Nothing to adapt.

## F4: system files' `#if` / `#elif` lines are read for (c) and (d)
- `system_files` / `collect_system_files` / `include_position` (new): every file of the include tree that is not
  verified, once, with the `#include` line of the verified file it first comes in through (the placement of
  system_read.cpp); no position for a preinclude (not tried).
- The loop at the end of `report_evaluated_otherwise`: the line's constants, and those of the lists it reaches (same
  code as for verified lines, factored into `system_constants` and `balanced_lists`, so the 1708 rule applies). One
  cause per system file; the message names the file and line. A file that cannot be read exactly:
  `preprocessor_scan_incomplete` at the include (never seen).
- **Skipped groups are read**: which lines the front end evaluated is not recorded. It cost nothing in the proofs.
- `pp_may_hold_constant` (new, pp_scan.cpp): reading every system header cost 3.4 s (840 files, 4.3 MB) to 5.8 s
  (971 files, 6.2 MB); the reach computation 0.04 s. A file is now read only if its bytes (splices joined) hold `u`/`U`/
  `u8` before a `'`, 18 characters of a number, a `\u`, a name with a byte from 0x80, or a name of a macro that reaches
  a system constant. 2 of 20 files read for the C test, 17 of 971 for the large C++ one. This is new code beyond the
  briefing and it decides what is skipped: **worth an audit's look**.
- Cost [R, front end with `silicon_timeout`, min of 5, load about 20, before -> after]:

| file (c++20) | before F4 | first form | final |
|---|---|---|---|
| pp_value_wraps_ok.c | 0.138 s | 0.233 s | 0.183 s (+33%) |
| 13 libc++ headers (probes/big.cpp) | 12.2 s | 16.6 s | 12.7 s (+4%) |
| macro_channel_libcxx_nested_ok.cpp | 6.3 s | 10.7 s | 6.9 s (+9%, median +11%) |

  The rest on the small file is the four-way reader over clang's and glibc's `<stdint.h>` (35 KB), which must be read.
- Messages: s1 and s2: at `s1.c` line 3 (the include): "the condition on line 2 of the system header
  ".../sysfix_auditf_2.h" holds the integer constant `9223372036854775808` in a condition, ...". For s2 the steered
  `-1 < SFB_BIG` sits in the same header, so one cause is given for both.
- Own variants (temporary `sysfix_auditf_4..7.h`, removed): through a second header, only by a reached list: refused at
  the verified include; `u'a'` in a skipped group: refused; a system condition over `UINT64_MAX`, `UINTMAX_MAX`,
  `SIZE_MAX`, `INT64_MIN`, `INT64_C`, `UINT64_C`: verified.
- Real headers: 0 of 20,146 `#if`/`#elif` lines in 8,458 files (/usr/include, libc++ 21, clang 21, GCC 15 and 16,
  include/, vlibc) write such a constant [R: edg-backend-2/scan.py]; the differentials refuse no existing test.
- Residual, as the record states it: pastes, `defined` in an argument and the GNU comma are not read in system files, so
  a system `#if -1 < TEN8(922337203685477580)` still goes unseen.

## Proofs
| | F1 to F3 | with F4 |
|---|---|---|
| kept Viper + map vs baseline | 33,624 identical, 24 only new | 33,624 identical, 24 only new |
| refusals vs baseline (command line left out) | 6,380: 8 differ, 16 new | 6,380: 8 differ, 16 new |

All differing or new files are this session's tests (`edg-backend-2/rej-changed.txt`); flips file:
`build/ci/s1/edg-backend-2-flips.md` (none). The baseline's command lines name `build/cerastes`, so the comparison
skips line 1 (`edg-backend-2/cmprej.py`), and each binary copy got its own `cerastes-fe.sh`.

## Accepted, real glibc headers, both modes, verified
`pp_value_wraps_ok.c`, `pp_system_limits_ok.c`, `pp_paste_system_constant_use_ok.c` (fixture), my `probes/scratch.c`
(the four constant macros and the audit's limits); `SSIZE_MAX` variant in c++20.

## Commands
- `flock build/ci/build.lock cmake --build build/cmake -j 8`: no warning. `scripts/format.sh --check`: 167 conform.
- `build/cerastes --selftest`: 1173 checks passed.
- `edg-backend-2/proofs.sh <bindir> <tag> 6` (rejtexts, then regen_vpr): exit 0 for both on f4; for f13 the last run of
  each half is good (an earlier start crashed for the missing wrapper and one was stopped by me).
- `cerastes verify` for probes and accepted programs, through `memrun`, one at a time.

## Not run, unsure
- Not run: run_tests.py (the new F4 tests appear in the differential: refused as exit 2, their expect lines not checked
  by me), SystemFixtureTests, lint_viper, run_selftests.py, check.sh.
- macOS: Apple's SDK headers were not seen; F4 reads them, so a constant there would refuse (fail closed). CI shows it.
- A preinclude's (position-less) report and the unreadable-system-file report are untested.
- Outside my files: record 0011 item 4 (c)/(d) may want one sentence on the byte test; `verifying.adoc` may want F4
  (a condition of a system header can now refuse the program at your `#include`).

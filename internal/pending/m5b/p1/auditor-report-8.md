# Re-read R5 (Opus), 2026-12-26 17:27Z to 17:33Z: `266e18b6f1..992fc2d89e -- src`

**Verdict: nothing blocks and nothing needs fixing; three notes. I found no program file that this pragma turns into a system file without a refusal, and nothing accepted now that the plain tip refused.** The diff adds no inhale, assume, axiom or encoding rule. [R] = run or read here, [I] = inferred. Build c1r5 (same md5 as `W/build/cerastes`); probes and outputs in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r5/{t,t2,t3,t4,t5,lib,out}`.

**Why it holds** [R, read]: the front end marks a file by this pragma only together with a new file record (`m5b-fork/src/preproc.c:3807-3863`), and never in the primary file (`is_include_file`). `reject_line_directives_pass` (`encode.cpp:52868`) walks those records, not the pragma's text, so the spelling does not matter. Files included below the mark inherit it, and `system_read.cpp` refuses them.

**Attacks** [R]: C23 and C++20, functions that break their contract. c1r5 ran 113 files, 97 of them also on the tip; 24 library files ran on both.
- **Own header, refused by `system_header_pragma_in_verify`:** plain, `%:`, splices, comments over lines, form feed and vertical tab, inside a macro's arguments (also opened in the header and closed in the primary file), `GCC` or `system_header` defined as macros, a word behind it, last line without a newline, under `#ifdef __CERASTES__`, in an `.inc` inside a body or a contract, in a class template, the primary file including itself.
- **Own header, refused otherwise:** `_Pragma` in three forms (`preprocessor_state_change`); `GCC SH` with `SH` a macro, a UCN, `??=` (front-end errors #1675, #169).
- **Header read twice:** skipped then live, live both times, by two names through a symlink: refused.
- **Primary file:** the pragma before an own header, in a macro's arguments, a contract or a body, or with CRLF: the wrong function is still reported (`error: postcondition`), an excess initializer stays an error there and in the own header after it, and the right twin verifies.
- **Library header (`library_fixture` hook, `bwrap` mount):** including a program header before or after the pragma, or through a program macro: `program_file_read_as_system`. Its own wrong function is still reported. Included by path in quotes: `system_header_pragma_in_verify`.
- **Against the tip:** the 66 files of `t` gave the same diagnostics. In `t2` the only differences are `GCC ivdep` lines, which c1r5 refuses and the tip accepts (intended). The library files gave the same results, the tip run on its own fixture path.
- **"The compilers only drop warnings by it":** gcc-16 and clang-21 give the same assembly with and without the pragma for one C header at -O0, -O2 and -O3. Beyond that sample [I]. `--selftest`: 1314 passed, in a read-only sandbox.

**Notes**
1. **`pp_scan.cpp:633-636` and record 0017:222 leave out one case.** An own header whose pragma is live only in the build's reading (`#ifndef __CERASTES__`) gets neither refusal and verifies (`t2/bo_good.c`). Harmless: its text is checked (`bo_bad.c` fails), the tip does the same, and 0017:235 states the general limit. One clause would do.
2. **Test cover:** one repository test expects `system_header_pragma_in_verify` for an own header, in the plain spelling (`tests/scalar/negative/reject_header_system_header_pragma.c`). The list was a second net behind it and no longer is. A negative each for the macro-argument form and the skipped-then-live header would pin the walk.
3. **The deleted `pragma_system_header_primary.c`** was new this session (not in `6be6ba957d`). Question 1606 records the reversal but not that a pre-registered `expect:` went with it; add that for the owner's review.

**Seen beside the diff, not from it:** in C, a library header's excess initializer passes silently with or without the pragma, on the tip too (`t3/l_soft*.c`).
**Not run:** the repository's test suites (`PrimaryFileSystemHeaderPragmaTests` read only, its two cases reproduced with `%:`), macOS. `frozen/c1g` vanished during my comparison with it, so I draw nothing from that build. Nothing of mine is still running.


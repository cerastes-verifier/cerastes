# Audit G2 (M4.5f3 session 3): the preprocessor-channel fix, auditor report 4

Snapshot `6c95ed26` (diff `refs/tmp/f3-s3-snap-g1..refs/tmp/f3-s3-snap-g2 -- src internal`). Read and run in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, frozen g2 binaries (sha256 prefixes: cerastes 355d566c6d80, cerastes-fe bac916268479; these match the implementer's report). Read-only, about 30 minutes, at most one verifier run at a time, nothing left running. My probes are in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s3/audit-g2/`. `v.sh <abs-file> <c23|c++20> [driver args]` reruns any of them. The native driver is `main_f.c`.

[R] means I read it in the code or saw it in output I produced. [I] means inferred.

## Verdict

**Blocking: 3. Should-fix: 1. Notes: 3.** So the answer to the question is yes: a program can still make cerastes read a different program from the one that is built. Three routes get past the scan, and each gives a verified verdict on a program whose native build breaks the `ensures`:

- a `-D` macro on the command line;
- a system header included by a path EDG does not flag as system;
- a pinned glibc macro that pastes a piece it holds (the record's "listed limit", which turns out to be reachable).

The lexical reader itself held against every attack in the briefing that I ran: trigraphs, lone `\r`, digit separators, `__has_include` outside `#if`, raw-string delimiters, `/dev/stdin`. The one exception is a UTF-8 BOM, and I found no way to exploit it.

## Findings

1. **blocking: a macro defined on the command line carries either target.** Location: `src/backend/annotation_checks.cpp:1978` (`pp_tainted_system_macros` skips `m->is_command_line_definition`). The driver accepts `-D` (`cerastes verify --help`: only `-D__CERASTES__` is refused). The scan reads only files.
   - Probe `audit-g2/d01_cmdline.c`:
     ```c
     CERASTES_GHOST(int g = CTR); int x = CTR; return x;   // ensures r == 1
     ```
     - `cerastes verify --std=c23 -DCTR=__COUNTER__`: **verified**, exit 0 [R].
     - gcc-16 and clang-21 with `-DCTR=__COUNTER__`: `f() = 0` [R].
   - Probe `d01b_cmdline_pragma.c`, with `-DPUSH=_Pragma("push_macro(\"N\")")` and `-DPOP=...pop_macro...` around a real `#define N 2`:
     - `cerastes verify`: **verified** [R].
     - gcc-16 and clang-21: `f() = 2` [R].
   - Fix: run the closure over every macro, with no command-line filter, or have the driver refuse a `-D` whose value holds a target token. Pin both probes.

2. **blocking: a system header that is "system" by path but not by EDG's flag is neither scanned nor tainted (verify mode).**
   - Location: `annotation_checks.cpp:1931-1941` (`own_source_file`, verify mode: `!is_system_file(path)`), against `:1784-1792` (`directive_in_system_file`, which needs `f->from_system_include_dir`) as used at `:1978-1979`.
   - The two tests do not partition the files. A file found by a quoted absolute path (or through an `-I` naming a system directory) is under a system directory by path, so it is not "own". EDG does not flag it, so its macros are not "system" either.
   - Probe `d02_abs_cdefs.c`:
     ```c
     #include "/usr/include/x86_64-linux-gnu/sys/cdefs.h"
     ```
     then `CERASTES_GHOST(int g = 0 __glibc_macro_warning1(push_macro("N")));`, `#undef N` / `#define N 2`, the `pop_macro` twin, `return N;` (ensures `r == 1`).
     - `cerastes verify`: **verified** [R].
     - gcc-16 and clang-21: `f() = 2` [R].
   - Control `d02b_std_cdefs.c` (`#include <sys/cdefs.h>`, otherwise identical) is refused at both lines with `preprocessor_state_change` [R].
   - So the answer to the briefing's question "is system header decided the same way as the rest of the back end" is: the scan's own-file test is the back end's (`is_system_file`, the same as `in_verified_file`), but the taint test is not.
   - Walk mode uses EDG's flag on both sides and so over-refuses there (fail-closed) [I].
   - Fix: taint by the complement of `own_source_file`, or simply taint every macro in `il_header.macros` (a macro of an own file that holds a target is refused anyway).

3. **blocking: the listed limit is reachable through a pinned glibc header.**
   - In C mode without `__USE_GNU`, `/usr/include/regex.h:410` defines `# define __REPB_PREFIX(name) __##name`.
   - The user writes only the piece `COUNTER__`. No `_` or `__` identifier is needed, so `pp_paste_pieces` finds no spelling. `__REPB_PREFIX` holds no target, so it is not tainted.
   - Probe `d03_regex_paste.c`:
     ```c
     #include <regex.h>
     ...
     CERASTES_GHOST(int g = __REPB_PREFIX(COUNTER__)); int x = __REPB_PREFIX(COUNTER__); return x;   // ensures r == 1
     ```
     - `cerastes verify --std=c23`: **verified** [R].
     - gcc-16 and clang-21 `-std=c23`: `f() = 0` [R].
     - C++20 is refused only by accident: g++ and EDG define `_GNU_SOURCE`, so the macro is the identity and `COUNTER__` is undefined [R].
   - Other pinned macros of the same shape: `link.h:31` `_ElfW(e,w,t) _ElfW_1(e, w, _##t)` (it can spell `_Pragma`) [I, not built]; `sys/ucontext.h:31` `__ctx(fld) __ ## fld`, which is the identity in the modes cerastes runs [R: probe `d03b` refused by EDG]; `sys/socket.h:78/82` `__##type##__` [I].
   - The record 0074 item 18 sentence "none found in the pinned headers" is false. The implementer's sweep grepped for the targets. It did not look for macros that paste a piece of one.
   - Fix: also taint any non-own macro whose replacement list has `##` next to an identifier that is a substring of a target (or add those operands to the piece pool). Pin `d03`.

4. **should fix: a UTF-8 BOM glued to a file's first identifier hides it.** `pp_scan.cpp` `is_id_start` takes bytes of 0x80 and above, so the scan reads `\xEF\xBB\xBF_Pragma` as one identifier. EDG strips the BOM: its `-E` output of `bom_ctr.h` expands `__COUNTER__` [R].
   - Probe `d07_bom_pragma.c`: a main file starting with BOM + `_Pragma("push_macro(\"N\")")` is **verified** [R]. That breaks the as-built rule ("a program whose own files hold ... `_Pragma` ... is refused").
   - I found no divergence through it. A file's first token reaches an annotation's argument only through `#include` inside a macro argument, which EDG accepts but gcc-16 and clang-21 refuse [R: `t_incarg.c`].
   - Fix: skip a leading BOM in `pp_identifiers`. Pin `d07`.

5. **note: record 0074 item 18 says a directive inside a macro argument is processed "by every compiler alike".**
   - It is not quite true. EDG and gcc-16 both run `#pragma push_macro` at argument collection (`t_pragma_arg.c`: `b = 1` in both).
   - clang-21 refuses `#pragma` and `#include` in macro arguments, and EDG accepts `#include` there while gcc refuses it [R].
   - I found no wrong verdict: wherever they differ, gcc or clang refuses the program. The sentence should be corrected.

6. **note: `#ifdef __CERASTES__` is a documented channel by design.** `d04_ifdef_cerastes.c` verifies `return 1` while the native build returns 0 [R]. The doc's spelled-out examples use it. It is outside this question; I mention it only so that the record's "channels" list stays honest.

7. **note: the scan re-reads files from disk after the front end.**
   - `/dev/stdin` and other non-regular files are refused by EDG (#1697 "not a regular file", `d05_stdin.c`) [R].
   - A regular file changed between EDG's read and the scan's read is still possible [I]. That is outside a reasonable threat model.

## Reproduced [R]

- The fix refuses Audit G's `m01` in walk mode (`--cerastes_walk`, `--il_display`, plain): exit 2.
- The verify-mode refusal ends with exit 2 and no verdict (`d02b`). I did not see `preprocessor_scan_incomplete` fire.
- EDG has trigraphs disabled in both `--c23` and `--c++20` ("support for trigraphs is disabled"; the `??/` does not splice).
- A lone `\r` is no newline in EDG (a `//` comment runs past it), which agrees with the scan.
- EDG accepts digit separators in C23, which agrees with the scan's pp-number.
- EDG reads `__has_include(<...>` as a header name even outside `#if`, which agrees with the scan.
- An invalid raw-string delimiter (`R"@(`) is an EDG error.
- The glibc system-macro closure works for `<sys/cdefs.h>` (`d02b`).

## Not reproduced

I did not re-run:

- the implementer's 48-case `attack.py`;
- the about 2300-program differential fuzz;
- the 14 verify-mode m0* runs;
- `regen_vpr`, `rejections.py` or the selftest.

My own sweep was a grep of `#define` lines in `/usr/include`, libc++ v1 and the clang resource headers, looking for target pieces next to `##` or at either end of the body. Not determined: whether any pinned macro supplies a target piece through its plain expansion (no `##`), for a user `XCAT` to paste. My grep found none, but it does not parse conditionals.

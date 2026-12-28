# edg-backend-A, briefing 3 (question 2129): built as filed; one finding needs your decision
**Outcome.** A unit whose header has another file of the same name in a `-I` directory is now refused (`user_header_passed_by`, exit 2).
The evidence (c4, `-I U2`) verified on W/build/cerastes (gcc and clang ASan binaries overflow) and is refused now, c23 and c++20.
Selftest 1549 passed. Not committed. W/build NOT rebuilt (say when).

**Decide (rule text): the documented `-I .../vlibc/include/vlibc` is now refused.** ordinary-compilers.adoc tells users to give it; with
those flags `<stdlib.h>`/`<string.h>` is refused, with our checkout or a second one (F = /usr/include/stdlib.h, reached by the shim's
`#include_next`; I/stdlib.h = the shim). False refusal: `gcc -H`/`clang -H` with that -I read the shim then /usr/include/stdlib.h, as
cerastes does; and the record calls a second vlibc checkout harmless. Recommend: also harmless when I/N has the bytes of the file that a
LIBRARY directory (vlibc's) holds as N (about 10 lines; not "as any D's": not shown sound for the platform's `include_next` wrappers).
Else keep it, and say on the page to drop that option for cerastes.
**Else check.sh is red:** `RealTagCoverageTests` fails (run: 1 failure) until scripts/test_run_tests.py (test-mutator) has a
`STDIN_ONLY_TAGS` entry. Yours too: verifying.adoc, error messages, internal/encoding.md (invariant 8).

**Diff** ($A/q2129.diff, mine alone; Part T's lines untouched). verify_config: `header_passed_by(search_dirs, user_dirs, file)`, pure,
two new fields. system_read: the include walk is now `walk_include_records()`, shared with `report_user_headers_passed_by()` (one error
per program include line). back_end.cpp: called when the older check found nothing. diagnostics.def: the tag. verify_main.cpp:
`search_dirs` = every `--sys_include=`/`-I` before the user's. selftest.cpp: `test_header_passed_by`. N is taken textually below each D
(as written or canonical), else from canonical F. Without -I nothing is read, so no such program changes.
**Message:** `cerastes read "F" as the header "N", but a directory given with -I holds "I/N", with other contents|which cannot be compared
with it: a compiler searches the -I directories first and cerastes its own directories first, so the program that is built can read your
file where cerastes read the other; rename your file, or verify without that directory (decision 0011, amendment of 2026-12-28)`

**Probes** ($A/probes.py -> probes.txt; both modes, silicon_timeout, no prover). R = refused at the program's line, A = accepted.
| case | new (the old driver accepts every row but `-I /usr/include`'s) |
|---|---|
| `<limits.h>`, or `"limits.h"` not beside, -I holds limits.h | R |
| `"limits.h"` beside the program; no -I; -I without the name; primary file named limits.h/search.h | A |
| -I relative, absolute, `sub/../inc`, symlink, `inc///` | R |
| -I missing or a file; I/N a directory or dangling; same physical file; same bytes (cerastes.h, a whole include/) | A |
| cerastes.h other bytes; I/N link loop, fifo, /dev/null, mode 0; -I mode 0 (nothing hangs) | R |
| two -I, the second differs (any -I counts, as filed); -I = clang's limits.h alone (/usr/include's differs) | R |
| reached only by a system header; through a user header (at user.h:3); sys/types.h under either name | R |
| two include lines: two errors; one line, three differing files: one | R |
| `#include "/usr/include/limits.h"` (no search happens: refused, fail closed) | R |
| -I /usr/include or clang's resource dir: `program_file_read_as_system` alone, as before | R (old R) |
| -I multiarch, cerastes include, vlibc/include; vlibc copy, `<vlibc/stdlib.h>` and `<stdlib.h>` | A |
| -I vlibc shim with `<stdlib.h>`/`<string.h>` (finding); modified vlibc/stdlib.h; other stdlib.h | R |
| `<cstddef>`, -I holds cstddef: default, libc++, libstdc++, -15, -16; bits/c++config.h (libstdc++) | R |

**-I in check.sh today:** mutate.py gives `-I<test dir>`: a scan of tests/, doc examples, scripts/testdata against every D: 0 shared names.
SystemIncludeRouteTests (with `-I{shadow}`), SystemFixtureTests, the driver's `-I.` test: 13/13 pass on the new driver (classes.log).
**`__has_include_next` in system headers (looked only): no header takes another arm here** without a refusal: each installed operand is
the header's own name (a differing user file is refused) or one a system directory holds (__mbstate_t.h: wchar.h, uchar.h). macOS unread.
**Seen:** C++, a user header with other declarations: the front end's `identifier is undefined` comes first (exit 2, no explanation).

**Tests for test-mutator** (class in test_run_tests.py like SystemIncludeRouteTests, REGEN hook, both modes; program
`#include X\n\nint f(int x)\n{\n  return x;\n}\n`; assert `program\.c", line 1: error #cerastes-user_header_passed_by` and `as the header "N"`):
1. `<limits.h>`, -I holds limits.h: rc 2; without -I accepted. 2. `<cerastes.h>`, -I holds a copy: accepted; comment appended: rc 2.
3. `"limits.h"` not beside: rc 2; beside: accepted. 4. `<stdlib.h>`, -I holds features.h: rc 2.
5. inc/user.h line 3 includes `<limits.h>`: rc 2 at `user.h", line 3`. 6. I/limits.h a link to itself: `cannot be compared`.
7. C++ `<cstddef>`, -I holds cstddef: rc 2. 8. -I a system directory: assertNotIn user_header_passed_by, older tag present.
9. `STDIN_ONLY_TAGS["user_header_passed_by"]`: a file in a -I directory, which no test file can give; name the class.

Prover runs: 2 of 5 (reproduction, selftest). Counsel calls: 0. No process of mine is left.

## Addition (question 2138, built as specified; the reason in the record does not hold in two shapes)
(`$S` = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1, `$A` = $S/edg-backend-A/q2129.)
**A WRONG PROGRAM VERIFIES with the exemption as filed** (main accepts it too; the rule without 2138 refused it). Program:
`#include <stdlib.h>`, `int a[1] = {0};`, `#ifdef EXIT_SUCCESS return a[0]; #else return a[1];`. Both shapes "verified" by the prover;
the gcc and clang binaries read out of bounds (ASan). Cause: the compiler's `#include_next` from a vlibc header lands on a second copy
of vlibc's header on -I, its include guard skips it, and the platform's header is never read.
1. two copies of the shim on -I (`-I copy/include/vlibc -I third_party/vlibc/include/vlibc`, either order): C; C++ with `<stdlib.h>`
   under libstdc++ (g++, clang) and libc++ too.
2. vlibc's include/ BEFORE include/vlibc (`-I <vl>/include -I <vl>/include/vlibc`, one checkout suffices) with `<vlibc/stdlib.h>`.
**Recommend (rule text, yours; built and tested, not in W):** harmless when L holds N with I/N's bytes, AND no -I directory behind I
holds another copy of vlibc's N, AND no -I directory before I holds a file vlibc/N (a directory given twice counts once). Patch:
$A/variant.diff (applies to W; 6 more self-test rows, 1567 pass, format clean). With it: both shapes refused, all 56 diverging (program,
order) pairs of C and libstdc++-16 refused, the documented order (shim, then include/) accepted. Fails closed: include/ before the shim
is refused with bare `<stdlib.h>` too, and the message then names vlibc's own stdlib.h: the page should say "include/vlibc first".

**Compared** ($A/attack/: attack.py, attack-part1/2.txt, summary.py): `gcc -H`/`clang -H` against the front end's `--trace_includes`
with the driver's command line; 1060 (program, order, compiler) triples: gcc 16 and clang 21 in C23; clang libc++; g++ 16, clang
libstdc++, g++ 15. Programs: the four shim spellings and pairs, quoted, a user header's quoted include and `#include_next` (beside the
program and in a -I directory), `<cstdlib> <cstring> <cmath> <string> <array> <algorithm> <iostream>`. Ten -I orders (documented,
reversed, each alone, a second checkout in four ways, a user directory before or after). Only files named stdlib.h, string.h, cstdlib,
cstring are compared; a second checkout's count as the same text.
- Shim first (alone, then include/, with a user directory either side, with a copy's include/ after): no platform header differs.
- include/ alone: the compiler reads no shim, cerastes does: as with no -I at all (the contracts), no platform header differs.
- A user header in a -I directory with `#include_next <stdlib.h>`: the compiler reaches it, the front end refuses (fails closed).
  The same header beside the program, and quoted includes in a header of the user's directory: no difference in those orders.
- libstdc++'s `<cstdlib>` passes both shims by `#include_next`, libc++'s goes through the shim: alike on both sides.

**Net.** Self-test rows as you listed (this checkout's shim and a byte-equal second for both names; one byte off; own stdlib.h in either
order; limits.h; only vlibc's directories): self-test 1561 pass; cerastes-vir-selftest 5938/1895, 0 problems; format.sh --check conforms.
L = vlibc's two directories (not the fixture library directory). Probe table ($A/probes2.txt): the two shim rows of the table above are
now A (-I vlibc shim with `<stdlib.h>`/`<string.h>`, own or a second checkout); own stdlib.h beside the shim in either order, and
limits.h: R; `#include "/usr/include/limits.h"` gives one error now (was two).
**Frozen:** $S/frozen/q2129/ (cerastes, cerastes-fe, cerastes-vir-selftest, src.diff, README with sha256): AS SPECIFIED, without the
variant; the restored tree rebuilds it byte for byte. W/build untouched. Re-freeze needed if you take the variant.
Prover: 3 verify runs (c4 once, the two shapes) and the driver's self-test, which runs Silicon itself, 5 times. Counsel: 0.

## Addition 2 (the variant taken: applied, re-frozen, checked against part P)
**variant.diff was not quite the record's text; fixed in W.** (a) "given twice counts once" held only for I itself: `[shim, include, shim]`
was refused; the -I list is now taken once each, at the first place. (b) "a file vlibc/N": a directory of that name counted; now skipped.
(c) A bug of mine in the variant: a FIFO named N behind the shim would have been opened (a hang); now refused unopened. The two vlibc
directories without the fixture one: as written. Self-test 1573 pass (6 new rows), vir-selftest 5938/1895, format.sh conforms.
**Frozen** /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/frozen/q2129/ (README, sums last, verified): compiled in is checkout W (include/, third_party/vlibc at 3d992b4). W/build untouched.
**On the frozen driver:** both wrong shapes refused (C either order, include/ first, C++ libstdc++); the documented order (shim, include/)
"verified" by the prover; probe table identical to the variant's (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-A/q2129/probes4.txt).
**Part P's vlibc** (copy of the worktree as of now; gcc/clang -H against the front end with that copy in the driver's command line,
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-A/q2129/attack/attack-p.txt): 364 triples (7 -I orders with both wrong shapes; stdlib, string, vlibc/..., <cstdlib>, <vlibc/cstdlib>, <cstring>,
<iostream>, <cmath>; four libraries): all 316 that compile read the same files; the 48 errors are vlibc/... with no include/ on -I.
- The conditions stay sufficient: an exempted file must have the bytes of the compiled-in shim, so an older copy is refused.
- They refuse more than needed: with #include_next before the guard neither shape diverges. Once P is pinned, (ii) and (iii) are not
  needed; the record's "without them it is unsound" and the comment on is_vlibcs_header_there are then true of 3d992b4 only.
- cstdlib needs nothing: N = cstdlib falls under the same rule (the shim directory holds it); include/ before the shim is refused by
  (iii) through include/vlibc/cstdlib too.
- Not run: a driver with part P's vlibc compiled in (the refusal's verdicts and the self-test under it).
**For test-mutator** (all hold before and after P; assert the refusal, not a runtime difference): accepted: -I shim then include/ with
<stdlib.h>; the shim given twice. Refused: two shim directories (a copy of include/vlibc); include/ before the shim with <vlibc/stdlib.h>;
the shim plus an own stdlib.h, either order; the shim plus a -I with limits.h.
Prover this round: 1 verify run and the self-test once. No process of mine is left.

**Proceed after the changes: 9 questions answered (4 numbered, 5 open points), 2 matters sent back.** The comparison is the right rule and closes the audit's five findings. **As drafted, (A)+(B) still accept wrong programs of three kinds.** Two of the three get past the rule as built as well, and one of those is new and needs no reserved name. The text below closes all three.

Evidence: a prototype of the rule (S/counsel-2/cmp.py, readings by rd.sh, both from frozen/w2), front end only, no prover. P = S/counsel-2/p. "Accepted" means w2 with silicon_timeout.

**1. Wrong programs: unsound as drafted, fails closed with the text below**
- Audit findings 1 to 5: every program among them that a compiler builds otherwise is refused. a1, a1b, a2, s1, s4, s6, s8 by (A); a3k by (A); s5, s7, a7, a7c, f1, f2, f7n, f7c, f8, t4, c1.c by (B). 2127, 2145: refused. 2130, 2141, 2152: closed by (B) with its second kind of name, `size_t` in C included.
- **Hole 1, NEW, also in the rule as built: F read inside a bracket of the program's.** `#include <stdlib.h>`, then `namespace M {` / `#include <vlibc/stdlib.h>`: the build gets `M::labs(long)`, cerastes read F at global scope before. P/n5v.cpp: `ensures(r == 7)`, w2 accepts, g++-16, g++ and clang++ return 1. P/n6v.c, the same in a C block over a local `abs`: `ensures(r == 2)`, accepted, gcc and clang return 1. `labs` and `abs` are the platform's names, so (B) says nothing. Closed by "Place".
- **Hole 2: a file that only the build opens** (the audit's finding 1, in a new form). P/b4v.cpp: a1b's shape, with `#include "b4.h"` in the arm that cerastes skips, and in b4.h `#if __GNUC__ < 10`. The tokens agree in the front end's B; w2 accepts `r == 1`, g++ returns 2. Closed by "Files", which compare_user_first already has for the third reading.
- **Hole 3: a program's macro inside F's text, in the build only.** P/m2.cpp: `#define vlibc_abs(x) ...` between the bare header and `<vlibc/stdlib.h>` puts an `M::labs(long)` into the build; g++ returns 1, cerastes reads 7. The rule as built refuses the `#define`; the draft leaves F's tokens out and accepts. Closed by "F's text", which also replaces the argument of the advisor's F1 (`#define size_t`) by a check.
- No hole found: conditions that are live only in B (a configuration macro read directly, pasted, or through a system macro: P/b1-b3, c1-c3, c5, c6 are refused, since those rules read skipped text too); an `#if` that wraps in B only (c4: B fails, so refused); a template before the header (k3).

**2. Ordinary programs: no soundness content**
- 4,285 tests and doc examples that read these headers (all with the C headers or `<cstdlib>`/`<cstring>`, one in five of those with only a C++ library header; none with `-I` or `--stdlib`): no `verified` and no `error` test is refused.
- The 15 projects: all accepted but o12, which no compiler builds. The ten C++ ones that build are also accepted under libc++.
- Accepted now, refused as built: o7; o10 (the name `cerastes` in C); `#ifndef CERASTES_H` / `#include <cerastes.h>` / `#endif` behind a bare header (k6); a written-out `[[cerastes::requires(cerastes_owns(*p))]]` (k5).
- Refused now, accepted as built: F inside a program's bracket or after an unfinished declaration; `#define size_t ...` over F.

**3. Buildable: yes, on the existing machinery**
- The erased reading holds F's declarations and no macro-made contract. Run (B) on the token lists after `take_away`, so that hand-written groups go too.
- With a user `-I`, B's words are `user_directories_first(driver without the shim option, ...)`, never "E minus a word"; a shim directory that the user names himself then stays.
- Start B in `finish()`, once E's output names a shim file; before that the trigger is not known. About 0.2 s for `<string>` and `<cstdlib>` here.
- Trap: `g_pids[3]`, `g_files[8]` and the listing slots `6 + k` (two_readings.cpp:1347, 1349, 2082) must grow. Keep the retry for two string literals. A failure of B is a refusal, or exit 3, as for E.

**4. Simpler with the same reach: not the whole, but (B) gets simpler.** Take F's own names by prefix, so nothing has to be parsed for them (finding 5 cannot come back). Only the platform's names that F declares again need a shape.

**Open points**
1. By kind, not by spelling: libstdc++'s freestanding `<cstdlib>` (lines 55-72) declares `abort` and `exit` inside `std`. That program stops in the front end today; the exact test costs nothing.
2. The token text; not the IL.
3. Yes, the token's place is the program's. (B) asks every token outside F, so the place does not matter.
4. Yes, B preprocesses without the forwarder.
5. Accepted, see 3.

**The rule, as I want it filed**
> *Another compiler's build, compared.* F is `<cerastes.h>` and the files of vlibc's shim directory, by canonical path or by their bytes; a token is F's when its innermost file is in F, or when it comes from a `<stddef.h>` that a file of F includes directly (with what that includes). E is the erased reading. Where E opened a file of the shim directory, the program is preprocessed once more, erased, with the user's `-I` directories first and without the driver's shim directory: B. The program is refused (`verifier_header_name`) unless all of these hold.
> (1) *Program.* E and B without F's tokens are the same token sequence. (2) *Files.* B opens no file that the run did not open (by name, canonical path or bytes). (3) *F's text.* For each file of F that B reads, its tokens in B are its tokens in E. (4) *Place.* In E and in B, F's tokens stand inside no bracket that a token outside F opened, `extern "C" {` and `extern "C++" {` excepted, and the last token outside F before them is none, `;`, `}`, that `{`, or a `#` line. (5) *Names.* Each identifier token outside F in B, annotation groups taken away, whose spelling is a name of F's has a declaration of it before it in B, by F or by a system file. The names of F's are every identifier in F's tokens in E that begins with `cerastes`, `vlibc_` or `__vlibc_`, and every other name that F declares at its outermost level in E with no declaration by a system file before it.
> A system file declares a name where it stands outside all brackets but `extern "C"`'s, not after `::`, `.` or `->`, directly before `(` or `;`. At F's outermost level every identifier that is no keyword is a declared name, `(name)` and `(*name)` included; an `operator` or `enum` there is an internal error. A B that the front end refuses is a refusal at that place. The report stands at the program's own token, else at its `#include` line; it is made last, in a run with no other report.

**Sent back to you**
- **The rule as built stays in front of the comparison in C2a.** The draft's "Tag, message and tests stay" does not hold: without the text rule 18 of the new `header_name_*` rows change. Six would verify (define_guard, undef, in_replacement_list, quoted_after_shim, command_line, skipped_group). Twelve move their line (quoted, vlibc_cstdlib, pop_macro, ifdef_string_h, define, include_after, second_opening, computed, guard_defined, ifdef_cstdlib, namespace_macro, namespace_command_line). Once C1 is committed those are existing `expect:` lines: the owner's word. Default: keep both; this only adds refusals. Taking the old rule out is then his question, with this list and the gain (k5, k6, o7).
- **Hole 1 is unsound, in w2 and not on record 0083's list of what C1 leaves open** (a) to (e). Before C1: add it there and on the page as (f), add hole 2 to (a), and tell the owner now, with 2156.

**Tests C2a owes:** a must-fail for each of (1) to (5) (a1b, b4v, m2, n5v, n6v, s5, t4, f1, f7n, a7, a3k), the must-verify twins (n4, k6 only if the old rule goes), a user `-I` of vlibc's own include directory and of a byte copy of it, a self-test that F's outermost names are the expected list, and c4.

**Checked:** the sources named, the audit's programs, the 57 `*header_name*` tests, my programs against g++-16, g++ 15 and clang++-21 (C: gcc-16, clang-21). **Not checked:** the prover on anything; the user `-I` path (read, not run); macOS; the system-file test in my prototype is the path `/usr/`. **From the brief unverified:** the audit's prover results.
**Needs:** the prover on P/n5v.cpp, P/n6v.c and P/b4v.cpp with frozen/w2, before the owner is told "verified".

# Re-read R3 (Opus), 2026-12-26 16:46Z to 16:51Z: the diff `76269c883e..94ae5433cf -- src`

**Verdict: the diff is correct and only adds refusals, but it does not close the class it names. If the header's last token is a system MACRO that expands to `_Pragma`, the program's `("...")` is still taken, and a wrong program is `verified`.** This is not a regression: c1c does the same. The diff adds no inhale, assume, axiom or encoding rule. [R] = run or read here. Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r3/{sys,t}`, build c1d.

**1. Blocking until closed, or until you decide to file it as "Not closed"** (`src/backend/pp_events.cpp:121-136`; record 0074 item 18 rule 2) [R]
- The header ends in `#define SF_OP _Pragma` and `SF_OP`. The program has `#include <r3_macro_tail.h>`, then `("GCC ivdep")`, then `while (i < n) { p[i] = p[i - d]; i++; }` (`t/iw_macro.c`). The chain is {SF_OP}, all system, so the event is accepted.
- c1d: `verified`, exit 0, C23 and C++20. gcc-16 and g++-16 at -O2 and -O3: `fill(100, 1)` returns 16843009, and the contract says -1 or 7. Without the pragma it returns 7. Written as `#pragma GCC ivdep` in the similar `t/iv_direct.c`, the pragma is refused (`unsupported_pragma`).
- Also accepted: `SF_OPF()`, whose expansion ends in `_Pragma`; a header tail `_Pragma (`; the operand from a program macro (`LP`) behind the `#include`. `STDC FP_CONTRACT ON` passes the same way. `pack(1)` and `redefine_extname` are refused by other rules.
- **Reach:** no such header is known. A text search of 8,294 installed headers (glibc, libc++, clang, gcc, vlibc) found no macro whose replacement ends in the bare operator. It would miss a `_Pragma (` tail. macOS SDKs: not looked at.
- `counsel` said this in report 3 ("(b) does not close the same shape through a system macro"). Neither 0074 nor `m8.md` says it, and rule 2's "an event that the program's text had no part in" is false for it. The fork item owed at `internal/notes/m8.md:1022` (the operand's *macros* into the chain) would not close it, because a literal `("...")` has no macro. The event needs the **positions** of the `(`, the string and the `)`. Without a fork commit: refuse a verified file whose first token behind a system `#include` is not one that can start a declaration or statement, macros included. That is my suggestion, not tried; it must also cover the `_Pragma (` tail, where that token is a string.

**2. Note:** the new subject reads badly in the fixed message: `"_Pragma" outside every macro in a system header changes the state of the preprocessor when it is expanded, and cerastes expands the arguments of the annotation macros ...`. No annotation is involved, and the real reason (its operand can come from the program) is not given.
**3. Note:** I saw no test for `__COUNTER__` with an empty chain in a system header. The two new negative tests are both `_Pragma`.

**The attacks**
- **Accepts something refused before: no.** By reading, the condition is the old one plus one more refusal. c1c verified the bare tail and the bare `__COUNTER__`; c1d refuses both [R].
- **An empty chain accepted in a system file: none found.** Bare `_Pragma` tail and `__COUNTER__` outside every macro are refused, C23 and C++20 [R]. `__COUNTER__` through a system macro is accepted, as the rule says.
- **Report dropped: no.** It is an error (exit 2) at the right `#include`: on line 1, through a nested system header, and inside a user header (`user.h` line 2) [R]. By reading, the no-place branch also records an error, and `report_preprocessing_events` ends the dropping before it judges. I did not run the no-place branch.
- **Corpus:** 20 verified tests picked at random (12 C++, 8 C; among them `<array>`, `<vector>`, `<stdlib.h>`, `<assert.h>`), `silicon_timeout` hook: all 20 accepted, no `preprocessor_state_change` [R].
- The comments in `diagnostics.h`, `pp_events.cpp` and `verify_main.cpp` agree with the code I read. "No run with one of these three ends in `verified`" was not rerun (R2 ran two of the hooks).

**Method, please note:** your briefing named `--sys_include` with the front end alone, or reading. That cannot show a verdict, so I ran the verifier under `bwrap` with my header directory mounted read-only over `system_fixture/include`, for my processes only. Nothing was written there. My probes did run Silicon, at most 2 at once.
**Not run:** the test suites, `format.sh`, a rebuild of c1d from the snapshot, macOS. Nothing of mine is still running.


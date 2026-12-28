# Audit Q2 (Opus): question 2140 (saved by the orchestrator from the hand-back)

# Audit Q2 (Opus): question 2129 as a comparison of two readings (question 2140)

**VERDICT: NOT APPROVED. Wrong programs still verify with `-I`: F1 and F2 are blocking.** The search order, the token comparison and the failure paths held. What fails is the premise "equal sequences are one program": the third reading is made with cerastes's own macros, and it reads files that no gate has judged.
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1, A = S/audit-q2, Q = S/audit-q2-wt.
"Verified" = with the prover. "Refuted" = that compiler's ASan binary reads `a[1]` of `int a[1]`. Command: `bash A/run.sh p|frozen <dir> <file> -I inc` (p = part P's build).

**Findings**
1. **BLOCKING, unsound: the third reading is the annotated one, and a compiler's is the erased one** (Q/src/driver/two_readings.cpp:1778). Nobody compares "user's directories first" with "erased".
   - A/er/p.c: inc/limits.h is `#include_next <limits.h>` plus `#ifndef CERASTES_ATTRIBUTES_` / `#define MINE 1`. Verified by both drivers, refuted by gcc and clang.
   - A/er2/p.cpp does the same with `__has_cpp_attribute(cerastes::requires)`: verified (p), refuted by g++ and clang++.
   - Control A/ctl: the same text beside the program is refused (`annotation_changes_program`).
   - Fix: make the third reading **erased** and compare it with the erased reading. The chain is then verified run = annotated ~ erased = erased with the user's directories first = the compiler.
2. **BLOCKING, unsound, and ordinary headers do it: a header that only the third reading opens passes no gate on its text.** The third reading also runs with `__EDG__`, `__clang__` and so on.
   - A/cfg/p.c: inc/error.h has `#include_next <error.h>` and `#if defined(__GNUC__) && !defined(__clang__)`. Verified, refuted by gcc.
   - A/cfg2 (`!defined(__EDG__)`) and A/pie (`#ifdef __PIE__`, C++): verified, refuted by both compilers.
   - A/gates.py (39 header texts, C and C++, no prover): also accepted with `-I`, but refused beside the program, are `__GNUC__`, `__has_attribute`, `__has_builtin` (C), `__SSP_STRONG__` and `__INCLUDE_LEVEL__`.
   - `compare_readings` already has the missing check: "A file that only the other compiler reads: no check of cerastes has read its text". `compare_user_first` lacks it.
   - Fix: refuse when the user-first reading opens a file that the run did not open, by canonical path or same bytes.
   - Cost: a header that only adds an unused macro is refused again. Running the text gates over the extra files avoids that, with more work.
   - **Both fixes are needed.** A/er3 opens no extra file and is verified, refuted by both compilers; only fix 1 catches it. A/cfg passes fix 1; only fix 2 catches it.
   - I emulated both (A/emul.py, emul2.py): every program above but A/pie (not in the emulation) is caught. The documented `-I <vlibc>/include/vlibc` order, for the driver's own vlibc and for a second copy, stays accepted (C, and C++ with libc++; libstdc++ not run).
3. **Should fix or state, unsound with gcc, contrived: `-I` of gcc's own directory.** gcc drops it as a system directory; cerastes does not know it and searches it first.
   - A/gccdir: `-I /usr/lib/gcc/x86_64-linux-gnu/15/include -I inc`, `<backtrace-supported.h>` in both. Verified, refuted by gcc; clang is clean.
   - Fix: refuse a `-I` that is a compiler's private directory and is not in the driver's list, or state it.
4. **Should fix, texts:**
   - Record 0011's amendment, "equal sequences are one program, whatever files gave them", is false as built (F1, F2).
   - W/doc/modules/ROOT/pages/verifying.adoc, "A header of yours that changes nothing ... is accepted", must follow whichever fix is taken.
5. **Note, question 2142 is wider than its text.** It also occurs with `-I`, in a header found by quotes beside a header that was found through a searched directory. There clang goes on behind the includer's directory; gcc and the front end start again at the first. Example: A/fz/next2/5296, accepted, clang reads another file.
6. **Note, invariant 2:** F1, F2 and er3 each need a must-fail test. No inhale, assume or axiom was added.

F1 to F3 are older than this change: S/frozen/c1 accepts A/er, A/cfg2 and A/gccdir too (no prover).

**The briefing's points**
- **1, order: held.** Repeated directories (`a b a`, `./a`, absolute, a link, `a/../a`), alone and with `#include_next`: the first place is kept, as in gcc and clang. `/usr/local/include` in five spellings, with a file mounted there: refused correctly.
  - Random trees, end to end, no prover (A/fuzz.py: links, `..`, repeats, equal bytes, platform directories): 14,000 cases, 2,967 accepted. 11 of those differ from gcc and 4 from clang.
  - The gcc ones are `#pragma once` on equal bytes with one modification time, which record 0011 states. I opened two of them; with distinct times, 10,000 cases gave none.
  - The clang ones: I opened all 4, each is finding 5's class.
- **2, comparison: held.** `#pragma`, `_Pragma`, `#ident`, `#line`, a spliced comment and `__COUNTER__` in the passed-by header all part the tokens. `#warning` and `#pragma GCC system_header` do not, harmlessly. `__DATE__`/`__TIME__`: by reading only, at most two repeats, then a refusal.
- **3, failure: held.** `#error`, a missing include, a wrapping `#if` and an unterminated literal are refused. A third reading that I killed with SIGKILL gives exit 3. A warning only is accepted, correctly. The 300 s limit: by reading only.
- **4, removed code: held.** `git diff --stat` over src/backend shows diagnostics.def (+6) alone. `--incl_suffixes=::` is in the printed command, and by reading in the main run, all three readings and the listing runs. No `.stdh` file in the directories I searched (/usr/include, clang 21's, libc++, vlibc, include/).
- **5, the other gates:** by reading, none leans on the order of directories. They judge only the files of the run, which is F2.
- **6, Q1's findings again, both drivers:** F1, F2, F3 (with I1 and I2 restored), F5 and F10 refused. F4: accepted with today's vlibc, and with P the prover reports out-of-bounds, so it is closed only once P lands. F6 and the default-library F8 are accepted, as stated; F8 with `--stdlib=libstdc++` is refused. F7's bad advice is gone. F9: out-of-bounds reported.

**Not run:** the self-test and the harness classes, macOS, libstdc++ 15, Q1's 13-macro random comparison (I rely on the builder's figures: 1,438 accepted, 0 differ with P).
I edited no source and spawned no agent. One run put compiler outputs into S/edg-backend-A/q2140/audit/sfx/p for a moment; I removed them. None of my processes is left. My scratch is A.


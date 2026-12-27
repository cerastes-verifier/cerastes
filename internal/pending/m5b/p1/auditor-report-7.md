# Re-read R4 (Opus), 2026-12-26 17:02Z to 17:10Z: the diff `94ae5433cf..266e18b6f1 -- src`

**Verdict: nothing blocks. The gate closes R3's class for every split shape I tried that gcc 16 or clang 21 builds.** Three further shapes still end in `verified`; no installed header I searched has the two that build. The diff adds no inhale, assume, axiom or encoding rule. [R] = run or read here, [I] = inferred. Probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r4/{sys,inc,t,t2,t3,t4,out,corpus}`, build c1e.

**1. Should fix (text, or your decision): a complete pragma at a system header's end binds to the program's loop** (record 0017 amendment, item 4; not a defect of this diff) [R]
- The header ends in `_Pragma("GCC ivdep")` through a system macro, or in `#pragma GCC ivdep`; the program's loop follows the `#include` (`t/whole.c`, `t/wholeline.c`). C23 and C++20: `verified`. gcc-16 and g++-16 at -O2 and -O3: `fill(100, 1)` returns 16843009 (contract: -1 or 7). clang 21 (C, -O3) returns 7.
- The program adds nothing to the pragma's text, so this rule rightly accepts it. 0017 says only "A system file's pragmas are the platform's"; I found no sentence saying that one can change the program's own code.
- **Same result, header included twice:** the first inclusion gives `SF_OP`, the second `("GCC ivdep")` (`t4/xmac.c`): `verified`, gcc-16 -O2 wrong. "One file" is one name, not one inclusion.
- **Reach:** 8,219 installed headers searched by text (/usr/include, libc++, clang 21, gcc 16, vlibc). 301 have a pragma as last text; I read the 25 commonest forms (all but a few), and none binds to a following loop. macOS not looked at.
- **Smallest rule (not tried):** in the annotated reading, refuse when a system file's pragma is followed, other pragmas aside, by a token of a verified file, unless it is on a short list (`diagnostic pop`, `pop_options`, `pop_macro`, `visibility pop`, `pack()`, `system_header`, `once`). It would not cover pragmas that persist, such as `GCC optimize`. Otherwise state it as open in 0017 and `m8.md`.

**2. Note: "whose tokens keep their files" (0074:970) is not true of a function-like macro's expansion** [R]
- All its tokens stand under the file that holds the closing `)`. Header 1 ends `SF_DO(GCC`, the program writes `ivdep`, header 2 begins with `)` (`t/do_close.c`): `verified` in both modes, with the program's word in the pragma.
- No compiler builds it: gcc and g++ 16 report an unterminated argument list at header 1's end, clang and clang++ 21 refuse an `#include` inside macro arguments. Any such shape needs both crossings, so it should stay unbuildable [I]. Please correct the sentence and name this as what the gate relies on.

**3. Note: `#undef` of a system macro between two system headers** changes the operand's text and verifies (`t2/undefonly.c`; harmless there: `GCC SF_HINT`). Only a macro's name can appear that way. I found no harmful case and did not look for one in installed headers.

**The attacks** [R]
- **Refused by this gate, C23 and C++20:** tails `SF_OP`, `_Pragma (`, `_Pragma("GCC ivdep"`, `SF_DO(GCC`, `SF_ID(SF_OP`; the tail in a nested system header or an own header; the operand from a second system header.
- **Refused by other gates:** `#line` and linemarkers that name the system file (`line_directive_in_verify`); `#include SF_USER_CONFIG` and `#include "own.h"` from a system header (`program_file_read_as_system`); a redefined operand macro, also in an own header, and `#pragma pack(push, SF_N)`, C23 only (`program_macro_in_system_file`).
- **Tail `SF_DO` (name only), program `(GCC ivdep)`:** not a macro call for gcc, clang or the front end; refused, C23 only.
- **Operator inside an annotation's group:** refused, whole or split, written by hand or through `CERASTES_CHECK`.
- **`-isystem` directories of the program:** the driver's help lists only `-I`, `-D`, `-U`. String concatenation behind the operand: self-test only, plus reading.
- **Gate's place:** by reading, the only `run_pipeline` call outside the self-test stands behind it, and an unreadable reading is exit 3. Every refusal by this gate gave one report. A program with no `_Pragma` of its own or the fixture's still verifies (`t/none.c`).
- **Refuses a verified program: none found.** 20 random verified tests (12 C++, 8 C; mostly C headers, plus `<array>`, `<cstdlib>`) and 10 small programs over 31 libc++/glibc headers, `silicon_timeout` hook: all reach Silicon.
- `--selftest`: 1311 passed, in a read-only sandbox.

**Method:** `bwrap` mounts as R3; at most 2 verifier runs at once within a batch, but for a short time two batches overlapped (up to 3). Some probes ran Silicon. Nothing of mine is still running.
**Not run:** the test suites (the four new negatives' headers read only), `format.sh`, a rebuild of c1e from the snapshot, macOS. **Not determined:** whether finding 1 also verified at the old pin; the old pin's build on `t/whole.c` settles it.


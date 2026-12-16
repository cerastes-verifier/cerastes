# edg-backend, M4.6 session 1: Step 0 (build, baseline, probes P93), then Commit R's encoder lines

Read first: `build/m4.6/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-6-chars-and-strings.md` §0, §1, §2 (all of record 0075's rule text; **the P93 table** closely), §3;
`internal/notes/m4.6.md` (the facts the planning read: sites and line numbers, the IL of a literal, vlibc, the
platform facts); `internal/notes/process.md` lines 120 to 140 (worktrees, builds, baselines). For the IL of
literals: `internal/il-inventory.md` about lines 3946, 4723, 6372. For vlibc's trust rules: record 0046 items 3, 4,
6, 8 (`internal/decisions/0046-vlibc-in-cerastes.md`), 0047 item 2 (shapes (A) and (D) of `recognize_heap_shape`),
0048 items 2 and 5.

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`; scratch under `build/m4.6/s1/edg-backend/` and `build/m4.6/s1/p93/`. **Machine share: 1
verifier run** (a `cerastes verify` or a Silicon `java`); the baseline's own tools use their `-j` (they run no
Silicon: the regeneration hook): `-j 8` while other agents work. Role name for your report and state files:
`edg-backend`.

## 1. Build (first: every other agent waits on it)

The worktree has no submodules and no build yet. Initialize the three submodules with `--reference` to the main
checkout's module stores (`/home/mborland/Documents/cerastes/cerastes/third_party/<name>`: `edg`, `silicon` (then
`silver` inside it, referencing the main checkout's `third_party/silicon/silver`), `vlibc`), then
`scripts/bootstrap.sh` (idempotent; Linux). Check `git submodule status` shows the pins with no `+`/`-`:
`third_party/edg` at `f6ef17b29e`, `third_party/silicon` at `6b540aa45e`, `third_party/vlibc` at `1636715f`. Then
`. build/env.sh` and confirm `CERASTES_ROOT` is this worktree. Write a line into your report with the times. **Tell
the orchestrator the moment `build/env.sh` and `build/cerastes` exist** (a short report-1 is fine), then go on.

## 2. The baseline (before anyone changes `src/`; no `src/` edit by anyone until you report it)

Into `build/m4.6/s1/base/`:
- `bin/`: frozen copies of `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and whatever
  `scripts/rejections.py --bin-dir` needs beside them (see how `internal/pending/m4.5f5/s4/tools/rejtexts.py` calls
  it), with an env file if the tools need one to point at the frozen binaries.
- `vpr/`: `scripts/regen_vpr.py --out build/m4.6/s1/base/vpr --cerastes build/m4.6/s1/base/bin/cerastes`.
- `selftest/`: the VIR self-test's output directory (`cerastes-vir-selftest <dir>`; never pass it `--help`).
- `rejections.txt`: `scripts/rejections.py build/m4.6/s1/base/rejections.txt --bin-dir build/m4.6/s1/base/bin`.
- `rej-out/`: `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.6/s1/base/rej-out
  build/m4.6/s1/base/bin -j 6` (the raw outputs; Commit R's proof compares texts against them).
Record each tool's command, exit, file counts and time in your report. **Report the baseline the moment it is in**
(a short report-2); then P93.

## 3. P93 (the plan's §2 table; files under `build/m4.6/s1/p93/`; C23 and C++20; this platform)

Each probe answers with evidence (`scripts/cerastes-fe.sh --c23|--c++20 --il_display`, `--cerastes_walk`, and
today's `build/cerastes verify` through the regeneration hook where Silicon is not needed): cite `il_def.h` fields,
il_display lines and the encoder's file:line. Each probe ends with **the outcome row of the table it selects**.
- **(a) String literals.** As an argument; a pointer initializer (local, global); an array initializer (local,
  global, `static` local; exact fit, shorter, longer than the array); `"abc"[i]` with a constant and a variable
  `i`; adjacent literals (`"ab" "c"`); an embedded zero (`"a\0b"`); `u8`, `L`, `u` forms; and where a literal is
  **no value**: inside `assert`'s expansion (record 0015), a `static_assert` message, an attribute's argument
  (`[[deprecated("x")]]`, `__attribute__((section("x")))` if accepted), `sizeof("abc")`. The question: **are the
  bytes and the length positively identifiable at each value site, and is each non-value site told apart from
  them** (by IL shape, not by guessing)? A use the front end folds to a constant (`"abc"[1]`) is accepted as that
  constant. A non-value site that cannot be told apart from a value site is a STOP.
- **(b) `<string.h>` and `<cstring>`** through a **draft shim** `include/vlibc/string.h` (write it under
  `build/m4.6/s1/p93/`, in `stdlib.h`'s shape: guard, `#include_next <string.h>`, `#include <cerastes.h>`, the six
  redeclarations inside `extern "C"` under `__cplusplus`, each on one line under its `// cerastes:trusted-contract
  vlibc: <name> <reason>` tag line, with item 14's contracts as far as today's `<cerastes.h>` can spell them: the
  string atoms do not exist yet, so mark where they go). **The vlibc side session** is writing the real draft on the
  clone's branch `m4.6-string` right now: before you write yours, run `git -C /home/mborland/Documents/cerastes/vlibc
  log --oneline main..m4.6-string` and, if it has commits, read its `include/vlibc/string.h`, `src/string.c` and
  `build/m4.6-string-report.md` (the last with `cat`, the first two with `git show m4.6-string:<path>`), use them as
  the drafts, and enter its fortify finding in (b). Never write in the clone. What (b) must establish, for the six
  declarations of glibc's headers and of the C++ `<cstring>`: qualifiers (`__restrict`), attributes (`__nonnull`,
  `__attribute_pure__`), asm labels or redirects, `noexcept`/`__THROW`, inline or fortified bodies, builtin folding of
  a call on a literal (`strlen("abc")`), with and without `-D_FORTIFY_SOURCE=2 -O2` as the driver would see it
  (what does the driver pass today?). The outcome rows: plain declarations → item 14 as written; a fortified or
  macro form active under the driver's options → the driver passes `-D_FORTIFY_SOURCE=0` and a program's own
  definition is refused; a spelling the ordinary compilers need in the shim → `vlibc_contracts.py` admits exactly
  that spelling; **an asm label on one of the six → STOP**.
- **(c) Conversions.** `char *` to `void *` at a call (C implicit, C cast, C++ implicit), `void *` to `char *` in a
  body (C implicit, C cast, C++ `static_cast`): is each a conversion node that names both types? (Outcome: yes →
  items 12 and 15; else STOP.)
- **(d) `main`.** `int main(int argc, char **argv)`, `char *argv[]`, a third parameter `char **envp`, `main(int)`,
  in both modes: the parameters as ordinary ones? What does today's encoder do with each (`encode.cpp` about
  40269, `check.cpp:1270`)? (Outcome: ordinary parameters → item 17; else STOP.)
- **(e) A `CERASTES_PURE` function with a body in the shim** (record 0046 item 3: a body in a library file is
  verified like user code; EDG's discretionary errors in system files): the three helpers of item 14
  (`__vlibc_byte_same(k, a, b, n)`, `__vlibc_byte_is(k, s, c, n)`, `__vlibc_bytes_equal(a, b, i, n)` recursive from
  the front with measure `n - i`; plain `char` parameters, index form) compiled natively in **two units of one
  program** (an `inline` with external linkage in C needs one external definition, or is it `static inline`? say
  what the header can use) under the header check's flags (`scripts/check_vlibc_headers.sh`; vlibc's CI flags
  `-Wall -Wextra -Werror`), gcc 16 and clang 21, C23 and C++20; and through cerastes: accepted, verified, silent?
  (Outcome: yes → item 14's helpers; refused or a diagnostic no spelling removes → STOP and ask.)
- **(f) The draft shim and a draft `src/string.c` through today's `cerastes verify`**, with item 3's atoms replaced
  by ranges with a count (`cerastes_reads_range(s, n + 1)` over an extra count, or whatever today accepts): **list
  every refusal**, file:line and tag (expected among them: `size_t` counts in a range, a quantifier and the measure
  `n - i`; `void *` on a definition; `__restrict`; the unsigned comparison written arithmetically). For each: is it
  one of items 12 to 15's lifts, or a form item 1 says is already accepted (then it is a finding, fixed in Part A:
  say so loudly)? Any other refusal → a record item (the orchestrator takes it to the advisor) or a STOP.
  **How to run the library form:** the driver's vlibc directory is compiled in (`CERASTES_TOOL_VLIBC_INCLUDE_DIR`,
  `verify_main.cpp:476`), and the reserved names come from the pinned headers at configure time. Do **not** change
  this worktree's `build/cmake` configuration or `build/env.sh` (the baseline and every other agent use them). If
  you need the library form, configure a **second build directory under `build/m4.6/s1/p93/`** against a scratch
  copy of vlibc (a `git clone --shared` of the clone into `build/m4.6/s1/p93/vlibc-draft` on a local branch, the
  draft files committed there: bootstrap refuses a detached HEAD) and say what it cost; or first run the bodies as
  user code in a user file (the same contracts on user functions with non-reserved names), which needs no build,
  and report both forms separately.

Report P93 as `edg-backend-report-3.md`: one table per probe (probe, command, output excerpt, the outcome row it
selects), the draft shim text and the draft `src/string.c` you used (or the side session's commit you read), and
your list of item 12 to 15 lifts with the encoder sites each touches. Do not change `src/` or `include/cerastes.h`
for P93.

## 4. Commit R, your lines (after the orchestrator says the baseline is in and `src/` is open)

`build/m4.6/s1/briefings/commit-r-homes.md` has the table and the proof. Yours: every `src/backend/encode.cpp` line
that names M4.6 (`grep -n 'M4\.6' src/backend/encode.cpp`: 38 at `b646f329`). When the other owners report their
lines done, you run the proof (you hold the frozen R binaries under `build/m4.6/s1/frozen/r/`) and report it as
`edg-backend-report-4.md`.

## Later (not now)

Part A (item 2: an array initialized from a string literal at `encode.cpp`'s string-initializer sites, about 3698,
16674, 16754, 16854) starts when the orchestrator files record 0075 and sends you its briefing. Until then: no
change to `src/` beyond Commit R.

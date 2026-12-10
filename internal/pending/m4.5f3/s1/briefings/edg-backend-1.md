# edg-backend, M4.5f3 session 1: Step 0 (build, baseline, probes P91), then Commit R's encoder lines

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §0, §1, §2 (items 1 to 3, 13, 20 and the P91 table), §3;
`internal/pending/m4.5f3/planning/syntax.md` (the syntax probes the planning ran; the files are in
`internal/pending/m4.5f3/planning/spikes/syntax/`); `internal/notes/process.md` lines 120 to 140 (worktrees,
builds, baselines).

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`; scratch under `build/m4.5f3/s1/edg-backend/`. **Machine share: 1 verifier run** (a
`cerastes verify` or a Silicon `java`); the baseline's own tools use their `-j` (they run no Silicon: the
regeneration hook) — keep them at `-j 8` while other agents work. Role name for your report and state files:
`edg-backend`.

## 1. Build (first: every other agent waits on it)

The worktree has no submodules and no build yet. Clone the submodules with `--reference` to the main checkout's
module stores (`/home/mborland/Documents/cerastes/cerastes/third_party/<name>`; `third_party/silicon`, then `silver`
inside it; every submodule in `.gitmodules` that the bootstrap needs), then `scripts/bootstrap.sh` (idempotent;
Linux). Check `git submodule status` shows the pins with no `+`/`-`: `third_party/edg` at `f0ed5525af`. Then
`. build/env.sh` and confirm `CERASTES_ROOT` is this worktree. Write a line into your report with the times. **Tell
the orchestrator the moment `build/env.sh` and `build/cerastes` exist** (a short report-1 is fine), then go on.

## 2. The baseline (before anyone changes `src/`; the orchestrator holds all `src/` edits until you report it)

Into `build/m4.5f3/s1/base/`:
- `bin/`: frozen copies of `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and whatever
  `scripts/rejections.py --bin-dir` needs beside them (it says "the directory of cerastes (and cerastes-fe.sh)"; see
  how `internal/pending/m4.5f5/s4/tools/rejtexts.py` and `rejections.command` call it), with a `fe-base.sh` or env
  file if the tools need one to point at the frozen binaries.
- `vpr/`: `scripts/regen_vpr.py --out build/m4.5f3/s1/base/vpr --cerastes build/m4.5f3/s1/base/bin/cerastes`.
- `selftest/`: the VIR self-test's output directory (`cerastes-vir-selftest <dir>`; never pass it `--help`).
- `rejections.txt`: `scripts/rejections.py build/m4.5f3/s1/base/rejections.txt --bin-dir build/m4.5f3/s1/base/bin`.
- `rej-out/`: `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s1/base/rej-out
  build/m4.5f3/s1/base/bin -j 6` (the raw outputs; Commit R's proof compares texts against them).
Record each tool's command, exit, file counts and time in your report. **Report the baseline the moment it is in.**

## 3. P91 (the plan's §2 table; files under `build/m4.5f3/s1/p91/`)

(b) can start before the build is done (it needs only gcc and clang: `CERASTES_GCC_CC=/usr/bin/gcc-16`,
`CERASTES_CLANG_CC=/usr/bin/clang-21`, and their C++ drivers).
- **(a)** `syntax.md`'s header (`spikes/syntax/cand_b.h`, with `cerastes_seq_len_` returning `__typeof__(sizeof 0)`
  as `syntax.md` §2 says: the header includes no other header), each macro (`cerastes_seq(T)`, `_empty`, `_of`,
  `_len`, `_at`, `_concat`, `_take`, `_drop`, `==`, `!=`, `?:` of two sequences) in a `pure` body, a contract, a loop
  invariant and a `check`, in C23 and C++20: `scripts/cerastes-fe.sh --c23|--c++20 --il_display` (and
  `--cerastes_walk`). For each: the IL shape of the type (the pointer-to-function type, its tag
  `struct cerastes_seq_tag_` and where the header's own declaration is) and of each operation (the routine called,
  the argument list, the casts EDG inserts, what `...` does to each operand). The question each answer must settle:
  **can the reader identify each operation and the type positively, in both modes** (by the header's own routine
  and tag declarations, not by name alone)? A shape EDG folds away (two operations giving one IL shape) → that
  function gets a distinguishing parameter, and you say which. Cite `il_def.h` fields and the il_display lines.
- **(b)** `spikes/syntax/ghost_final.c` with `CERASTES_LEMMA` and `CERASTES_GHOST`, and the (a) file, through gcc
  and clang, C23 and C++20, `-Wall -Wextra -Wpedantic -Werror -U__CERASTES__ -I include` (the draft header beside
  them), linked with a `main`; plus a file with a mistyped operand (a `cerastes_seq(long)` concatenated with a
  `cerastes_seq(int)`; a sequence where an integer index belongs; a pointer as an element). Outcome wanted: silent on
  correct code; the mistyped operand refused natively too where a macro can make it so (say which can and which
  cannot). A diagnostic on correct code → change the draft header until silent and report the change.
- **(c)** `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c` through `build/cerastes verify --keep-vpr` (the
  unmapped Silicon error at an instance measure: `internal/notes/m4.5f.md`, "An unmapped Silicon error"), and a loop
  with an instance measure made to fail the same way. For each: Silicon's raw output (the id, the reason, the
  position: line and column in the `.vpr`), and which `.vpr` line it is (the `decreases` line of the method or the
  loop?). Outcome wanted: one id and reason, at the `decreases` line.

Outside the table's outcomes (none positively identifiable; correct code that warns whatever the header does; an id
not at the `decreases` line) is a STOP: report and wait. Report P91 as `edg-backend-report-2.md` (one table per
probe: probe, command, output excerpt, the outcome row it selects), and draft the header text you propose for
record 0074 items 1 and 2 (the exact macros and declarations) in the report; do not write `include/cerastes.h` yet.

## 4. Commit R, your lines (after the orchestrator says the baseline is in and `src/` is open)

`build/m4.5f3/s1/briefings/commit-r-homes.md` has the table and the proof. Yours: the `src/backend/encode.cpp`
lines (635, 639, 1735, 1744, 2368, 9555, 9590, 10432, 23593, 23608, 27534, 29540, 29566, 29604). When the other
owners report their lines done, you run the proof (you hold the frozen R binaries under
`build/m4.5f3/s1/frozen/r/`) and report it as `edg-backend-report-3.md`.

## Later (not now)

Part A2 (`<cerastes.h>`, the type's recognition, item 2's operand typing, items 3, 6 and 7 in the reader) starts
when the orchestrator files record 0074 and sends you its briefing. Until then: no change to `src/` beyond Commit R.

# edg-backend-v2b, M4.6 session 3: build V2 (record 0075 item 15: vlibc's own sources verified)

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/GO-V2`; the design you build,
`build/m4.6/s3/part-v2-encoder.md` (all of it); the designer's state file and report
`build/m4.6/s3/edg-backend-v2-state.md`, `edg-backend-v2-report-1.md` (read only; start
`build/m4.6/s3/edg-backend-v2b-state.md`), its probes `build/m4.6/s3/edg-backend-v2/p/`; record 0075 item 15 (its block
"As designed"); V1's fix report `build/m4.6/s3/edg-backend-v1c-report-1.md` (what V1's code now is: B1's
`program_gives_restrict`, S1's `library_callee_ok`). **Your files:** `src/backend`, `src/driver`,
`include/cerastes.h`, the build (`CMakeLists.txt`, `tool_paths.h.in`), `internal/encoding.md`,
`internal/il-inventory.md`. You hold `encode.cpp`. Role name: `edg-backend-v2b`. Machine share: 1 verifier run (2 when
you time the include test alone); builds `-j 8`.

1. Implement item 15 as designed with `GO-V2`'s decisions: the path rule (`vlibc_source_definition`), `lib_trust`'s
   defined variant, shape (B) for a definition and the one conversion rule in its body, the self-test option with its
   compiled-in directory, the refusals and texts of the design's §5, the `internal/encoding.md` paragraph.
2. Build here (`flock build/m4.6/build.lock cmake --build build/cmake`), then `rsync -a --delete src/ include/ scripts/`
   into `.claude/worktrees/m4.6-vlibc` (the clone's working tree is `m4.6-v` `3e4d20f`, whose `src/string.c` has the
   loop annotations) and build there.
3. Probe with the m4.6-vlibc binary (regeneration hook first, no Silicon): a C unit `#include <../src/string.c>` is
   accepted with no diagnostic; the design's §1.3 attacks each refused (a user file named `src/string.c` outside the
   vlibc tree, a copy, a `#line`, a C++ unit, a standard name, `inline`/`static`, a contract repeated differently, a
   `vlibc_malloc` definition); the self-test option on a scratch twin in a file outside `tests/vlibc/negative` gives
   exit 2. Then **time the include unit on Silicon alone** (one run, `uptime` before it, the driver's default limit and
   once with `--timeout=900` if it does not finish): **report that time to the orchestrator by message at once** (over
   120 s is a question for the owner).
4. Regressions: your design's §1.3 probes, the 597 probes (`build/m4.6/s3/edg-backend/runprobes.sh` against
   `out-q2`), V1's tests under `tests/vlibc/` through the hook (each as before), `regen_vpr.py` over the corpus on the
   pinned-vlibc build against `build/m4.6/s3/q2/vpr` (only new files and known test edits differ);
   `scripts/format.sh --check`.
5. Freeze both builds to `build/m4.6/s3/frozen/v2/` and `frozen/v2-vlibc/` (README written last). Report
   `build/m4.6/s3/edg-backend-v2b-report-1.md` and hand back. Do not run `run_tests.py`. Never pass `--help` to
   `cerastes-vir-selftest` (it makes a `--help` directory).

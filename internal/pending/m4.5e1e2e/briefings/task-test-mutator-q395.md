TASK (question 395, answered by the owner on 2026-12-01: "Follow recommendation for 395"). A FLIP THE OWNER
APPROVED: the only existing `expect:` rows you may move in this task are the twelve named below.

What is wrong. `main` is red on macOS: tests/memory/negative/matrix_row_truth_const.cpp [c++20] and
tests/memory/negative/matrix_row_truth_const_c.c [c23] fail there and pass on Linux. Both platforms REJECT
all twelve programs (fail closed); the tag differs. The twelve rows are the files' `assert(...)` lines, and
`assert` is the platform's own macro, so what the front end folds differs between macOS and glibc.
Measured on the Mac on this session's base build (build/m4.5e1e2e/q395/mac-run.txt: 0 passed, 2 failed, no
other row differs, the frontend-warning rows included) and the same in GitHub's macos-27 job
(run 46049660361):
- matrix_row_truth_const.cpp, lines 223, 385, 547, 709, 871, 1011 (`assert(g[1]);`, `assert(&g[1][2]);`,
  `assert(gu.m[1]);`, `assert(&gu.m[1][2]);`, `assert(sm[1]);`, `assert(&sm[1][2]);`): the file expects
  `rejected cerastes-array_address_null_test`; macOS gives `cerastes-unsupported_expression` at the same line.
- matrix_row_truth_const_c.c, lines 298, 460, 622, 784, 946, 1086 (the same six forms): the file expects
  `rejected cerastes-unsupported_expression`; macOS gives `cerastes-array_address_null_test` at the same
  line.

What the owner approved (decision 0031's `platform:` mechanism; tests/README.md, the paragraph on
`; platform: macos` / `; platform: linux`, and the three existing `platform: macos` tests
tests/scalar/negative/reject_assert_shape_*.c are the model):
1. In each of the two files, the six `assert` rows lose their `expect:` lines (and any `frontend-warning`
   row at those six lines), and each of those six program lines KEEPS ITS LINE NUMBER with a comment in
   place of the lost expect line (the M4.4c rule: no other row of the file may move). The `assert` statement
   itself leaves the function (so the file no longer depends on the platform's macro) only if every other
   row of the file keeps its line; otherwise say how you kept the lines.
2. The six forms go into platform-tagged files, one pair per mode:
   - `platform: linux`: the expectations exactly as the two files have them today (tag and warning rows),
     which the box will confirm;
   - `platform: macos`: the same programs with the tags macOS gives (above). Their warning rows are not
     known from the failing run (the harness printed only the wrong diagnostics): register them as the Linux
     file has them, and the orchestrator runs the two macOS files once on the Mac and gives you the output;
     a correction after that first run is a question-160 correction and is listed.
   Each new file has its `twin:` line, a `Pins:` comment naming record 0064 item 5, question 395 and the
   platform's `assert` as the reason, and both `// mode:` lines as the originals have them.
3. scripts/run_tests.py --check-headers passes; the two original files and the two `platform: linux` files
   pass in the `work` lane in their modes; `rejections.py --base` differs from R3's base only by these
   files. You cannot run the `platform: macos` files on the box (they are skipped there): say "not run on the
   box" for them, and do not run anything on the Mac yourself.
Report: the files, each moved row with its old and new place, the runs and their results, and what was not
run.

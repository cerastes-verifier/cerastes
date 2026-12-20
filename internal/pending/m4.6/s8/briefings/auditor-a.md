# auditor-a (M4.6 session 8): Commit A, the driver's macOS `-D_FORTIFY_SOURCE=0` (scoped read, 30 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8`).
You cannot write files: write your report to a scratch file of your own choosing that you can create (if none, put it
in the hand-back) and hand back its path, the verdict (PASS / PASS WITH SHOULD-FIX / BLOCKING) and the blocking list.
The orchestrator saves it as `$S/auditor-report-a-1.md`. **Machine share: 4 verifier runs** (only no-Silicon probes
or direct Silicon under `setsid timeout`; no `run_tests.py`). Time box: 30 minutes (one scoped read: this is a
CI fix, not new encoding semantics; the encoding is unchanged).

**What to read.** The snapshot `refs/tmp/m4.6-s8-a` (`dcf225ab`), checked out at `$S/audit-a` (read only; `third_party/`
is not populated there: read vlibc's header at the main worktree,
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/third_party/vlibc/include/vlibc/string.h`). Its diff
against the tip `07708f61`: `$S/audit-a.diff` (`src/driver/verify_main.cpp`, 6 lines; record 0075 item 14's new
paragraph "**macOS (amended in session 8 ...)**" and P93 (b)'s row). Background: session 7's diagnosis
`internal/pending/m4.6/s7/mac/edg-backend-mac-report-1.md`; Apple's headers as fetched this session:
`/tmp/claude-1000/s/725945654988/scratchpad/applehdr/_common.h` and `_string.h` (Libc main on GitHub; the SDK on
GitHub's macos-27 runner may differ in detail). The frozen binaries of the change: `$S/frozen/a/` (Linux build; the
`#if defined(__APPLE__)` is compiled out here, and `object_identity.py` found all 34 TUs identical to the tip's).

**Questions (soundness first; each answer [R] with file:line or a probe, or [I]):**
1. The record's argument that verifying the unfortified call is sound for the fortified native program: is it right
   for `memcpy` and `memset` (`__builtin_object_size(d, 0)`) and for `strcpy` (`__builtin_object_size(d, 1)` at level 2,
   the innermost subobject)? In particular: **can a cerastes range** (the destination `owns_range(dest, n)` of these
   contracts, from an array, a member array, a matrix row decayed to `char *`, a pointer local into one, a counted heap
   block, a range parameter) **ever extend past the end of the innermost array that holds its first element?** If one
   can, give the program (a `strcpy` into `m[0]` of a `char m[2][4]` running into `m[1]`; a `char a[4]` member followed
   by another member); then say whether it is a pre-existing unsoundness of the model independent of fortification
   (C forbids running past the subobject) or only a gap in this argument.
2. Does the define change anything on Linux or WSL (the preprocessor removes it; the probe words are the tip's)?
3. Does a macOS program have a way to get fortified calls verified anyway (a `#define _FORTIFY_SOURCE`, an `#undef`,
   a `-U`/`-D` option the driver refuses or not, `__OPTIMIZE__`, C++ through `<cstring>`), and is every such route
   fail closed (refused, never verified against the plain contract while the native build runs something else that
   could do more than the plain function)?
4. Anything in the record's new text that is not true of the code or of the headers as read.
Report: verdict, blocking items (each with the program or the line), should-fix items, what you did not check.

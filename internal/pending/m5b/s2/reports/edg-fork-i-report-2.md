# edg-fork-i report 2: Part I is committed on m5b-i (b4a40ed591)

Diagnostic `pp_value_wraps` (number 3656 on this branch; use the tag, the number moves with upstream merges). A remark;
`--diag_error=pp_value_wraps` makes it a hard error, system headers included.

[R] `GH-pp-wrap*` (9 files, 27 cases) pass in cpfe and cpfe-cp; on the parent build they fail (`$S/i/base-bin`).
[R] The probe matrix (150 expressions, 4 modes, `$S/i/out/table-new-err.txt`) fires as T-I says, and the other
diagnostics of every row are unchanged; without an option nothing changes but remarks under `--remarks`.
[R] 338 compiles of the standard C++ (libc++ 21), C and POSIX headers in clang 21 mode with `--diag_error=3656`: no
hit (`$S/i/probes/hdrs.py`; 4 header names do not exist). `<cerastes.h>` too: none. Other targets' headers: not run.
[R] 29 cases of the tests that enable remarks: only the new test differs from the parent.
Not run: the EDG suites (edg-fork-m, on the box).

For the auditor: one known doubled report: an over-large literal in an `#embed` parameter gets #23 and the new
diagnostic. Unsigned character constants differ from the compilers without any wrap (`$S/i/char-constants.md`).
For the pin move: cerastes adds `--diag_error=pp_value_wraps` (verify mode); `#embed` is refused by cerastes already.

# edg-backend-v2, M4.6 session 3: V2's encoder and driver half (record 0075 item 15): design

Read first: `build/m4.6/s3/briefings/common.md`. Then **record 0075** items 12 to 15 (15 closely) and record 0048 items
2 and 5, record 0046 items 3, 4, 6, 8 (vlibc's headers, the trusted contracts, library files); the V1 design and build
reports `build/m4.6/s3/part-v1-encoder.md`, `build/m4.6/s3/edg-backend-v1b-report-1.md` (what V1 built: shape (B),
`byte_vtype`, the `restrict` rule); the vlibc side session's report
`internal/pending/m4.6/s1/vlibc-side/m4.6-string-report.md` §"What cerastes may refuse in the bodies"; P93's report
`internal/pending/m4.6/s1/edg-backend-report-3.md` §5 (`f_void.c`: a user definition with `void *` parameters). **Your
files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`,
`internal/il-inventory.md`. Role name: `edg-backend-v2`. Machine share: 1. **No `src/` edit until
`build/m4.6/s3/GO-V2` exists** (V1's encoder code is in audit; a fix from it may come first).

**Item 15 to design** (`build/m4.6/s3/part-v2-encoder.md`):
1. **The path rule:** how the driver and encoder know that a definition is in a vlibc source file (a file under
   `<vlibc>/src/`, `<vlibc>` the vlibc tree the build reads: the pinned `third_party/vlibc`, or `CERASTES_VLIBC_SRC`'s);
   how a test under `tests/vlibc/` "includes the source" (a test file that `#include`s `src/string.c` by a path the
   driver resolves, or another way: say which and why) so that cerastes's own check verifies vlibc's bodies at the
   pinned commit (question 590); C23 only (libvlibc is compiled as C): a C++ translation unit reaching a vlibc source
   is refused. Positive identification: a user file named like vlibc's (`src/string.c` in a user tree, a symlink into
   the vlibc tree, a `#line` directive) must not become a vlibc source file.
2. **The definition of a reserved `vlibc_<name>`** accepted in a vlibc source file and nowhere else (today refused as
   a reserved name: find the rule), verified against the contract of its declaration in vlibc's header (the
   definition repeats no contract of its own, or repeats it token for token: say which the code can check); every
   other unit trusts only that contract. The definition of a byte-range routine reads its `void *` parameters as item
   12 does, and in its body a `void *` parameter converts **once** to a pointer to plain `char` (with its qualifiers)
   and to nothing else (`const char *s1 = __s1;` or the cast form; P93 (c)'s IL); a `void *` result is returned as the
   parameter or the converted pointer (`__r == __dest`).
3. **The self-test option** of the driver (as `--cerastes_verify_selftest=silicon_timeout` is one) that reads the
   test's own directory as a vlibc source directory, so that the must-fail twins under `tests/vlibc/negative/` (a copy
   of a body with one seeded fault) are verified as vlibc sources; the argument that it cannot weaken a proof (a
   definition is still checked against the header's contract; every other unit trusts only that contract; an option a
   user could pass is not a self-test option: how is it kept to tests?).
4. What the bodies of `src/string.c` (`git -C /home/mborland/Documents/cerastes/vlibc show m4.6-v:src/string.c`) meet
   today in the encoder beyond 1 to 3 (the side report's list: reserved parameter names, `(char)byte`, `c % 256`, `int
   a = s1[i]; a += 256`, loop exits with `&&`, `for (size_t i = 0U; …)`): probe them as user code (names changed, `char
   *` parameters) with `build/m4.6/s3/frozen/v1-vlibc/` through the regeneration hook, and list each refusal with the
   item that lifts it or the rewrite of the body that avoids it (the vlibc-owner is writing the loop annotations now:
   tell the orchestrator any body shape the encoder cannot take, early, in a message).
5. Every refusal kept or added, with message and tag; the `internal/encoding.md` paragraph; what `check.cpp` or the
   lowering would need (expected: nothing).
Hand back report 1 (`build/m4.6/s3/edg-backend-v2-report-1.md`) with the design.

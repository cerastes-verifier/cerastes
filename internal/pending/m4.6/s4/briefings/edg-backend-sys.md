# edg-backend-sys, M4.6 session 4: design of question 628's refusal (no `src/` edit before `build/m4.6/s4/GO-SYS`)

Read first: `build/m4.6/s4/briefings/common.md`. Then: `internal/questions.md` question 628 (the last entries);
`internal/pending/m4.6/s3/auditor-v2-report.md` §1 S3 and §10 (the finding, its probes and table); decision 0011
(`internal/decisions/0011-verify-driver.md`) items 2, 4 (with its sub-item "No program macro inside a trusted file") and
5; decision 0046 item 3; record 0075 item 15's "As designed" paragraph (vlibc's own sources, included as
`#include <../src/string.c>` through the driver's `--sys_include=<vlibc>/include`); `src/driver/verify_main.cpp`
~520-720 (the `--diag_error` list and its reasons; "a system file is never the subject of a run");
`src/backend/il_query.{h,cpp}` (`seq_in_verified_file`, `seq_in_library_file`), `src/backend/render.h`
(`seq_is_in_system_file`), `src/backend/macro_channel.cpp` (how Commit M classifies protected files);
`internal/il-inventory.md`'s source-file facts. **Your files (after the go):** `src/backend`, `src/driver`, the build,
`internal/encoding.md`, `internal/il-inventory.md`. Role name: `edg-backend-sys`. **Machine share: 2** (no Silicon in
the design; probes through the regeneration hook). Probe binary: `build/m4.6/s4/frozen/s3end/` (the worktree's
current source; `cerastes-fe.sh` there for `--il_display`). Another agent (edg-backend-v2c) is editing
`src/backend/encode.cpp` now for V2's last fix: you write no `src/` file until the go, and the go comes after V2's
commit.

## The finding (question 628, the owner's default (a))

The driver promotes four front-end warnings to errors because "verifying would silently prove another program"
(#1162 excess initializers, #1422 a multi-character constant, #138 `register` array subscript, #1828 a string too long
for its array). EDG drops its own diagnostics in a file it reached as a **system file** (found through a system include
directory). cerastes decides by **path** which files it verifies as the program's own. So a file of the program's
own, included as `#include <../../<path>/user.h>` through any system include directory (the driver's own
`--sys_include` directories: the platform's, `<cerastes.h>`'s, vlibc's include), is verified by cerastes as the
program's own while the front end relaxes it: the four constructs reach the encoder (Audit V2 §10's table: "accepted"
= encoded with no diagnostic). No wrong verdict was shown; the rule is fail closed.

**What is to be built** (the record text is the orchestrator's, written from your design): a file that cerastes
verifies as the program's own (every position the encoder reads as the program's text) and that the front end reached
as a system file is **refused**, at the `#include` that reached it (or the first position in it, if no include line
is known), with a message that says why (the front end relaxes its own errors in a file reached through a system
include directory; include it with quotes or through a non-system directory). **Exempt:** exactly record 0075 item
15's class, vlibc's own source files (their text is checked by `scripts/check_vlibc_headers.sh`, compiled as ordinary
files with no diagnostic allowed). Positive identification: a file is "verified and system-reached" only by the two
facts read; a file the front end flags as system that the path rule classifies as system or library is unchanged.

## The design (write `build/m4.6/s4/part-sys-encoder.md`, then hand back and wait)

1. **The IL fact**: how the front end's "reached as a system file" flag is read for a file and for a position (the
   source-file record, the include's search directory, whatever `seq_is_in_system_file` reads), shown with
   `--il_display` and the code, for a quoted include, an angle include through a system directory, `<../..>` routes in
   C and C++, the main file, and vlibc's source route. **An EDG change is a stop** (the configuration option route of
   Commit M was ruled not an EDG change, question 626; say if you would need one).
2. **Where the check goes** (the driver after the front end, the encoder's start, beside the macro channel's gate;
   note from session 3: the macro channel's gate is the last step of `verify_encode` and reports only when nothing
   else did, so a new rejection must not rely on it), how it reports once per file, the tag (an existing one or a new
   one: a new tag needs its `diagnostics.def` line, a page line in `doc/` and a rejected test), the message text.
3. **The survey**: every existing test and doc example whose unit includes a program file through a system include
   directory (search `tests/` and `doc/` for `#include <../`, `#include <./`, and any include resolved through a
   `--sys_include` path; and the harness's vlibc path wrapper). Expected: none besides V2's
   (`tests/vlibc/string_src.c`, its twins, `user_tree/`). Any existing test whose verdict would change is a STOP for the
   orchestrator (an existing `expect:` line outside the plan's Flips).
4. **Tests** (the test-mutator writes them; you list them with their expected lines): the four constructs through the
   `<../..>` route in C and C++ (refused by the new rule), the same file through quotes (the front end's own error), a
   construct-free program file through the `<../..>` route (refused: the rule is the route, not the construct), vlibc's
   route (`tests/vlibc/string_src.c` unaffected), a real system header (unaffected).
5. **macOS**: what differs there (the SDK's include directories, `-isysroot`), for the handoff's CI list.
6. Cost: the `src` diff size, and which existing programs' Viper or maps could change (expected none).
Write `edg-backend-sys-report-1.md` (the outcome and the design's path) and hand back.

# edg-backend-B, report 1: the build's check (record 0083 item 6)
**Outcome: built and measured, not committed. The list of switches is item 6's (the measured list has not come). Owed: part B's self-test (tests, scripts, src/driver are not mine).**

Files: include/cerastes.h (CERASTES_BUILT_WITH_LIBSTDCXX/LIBCXX, C++ only, one `;`, one line per switch; oldest standard C++11, as the header's);
src/backend/macro_channel.cpp (exempt_build_checks, written_build_check); annotation_checks.{h,cpp} (two NameReads hooks, is_build_check_macro,
message); internal/encoding.md (one bullet). cerastes_run.h untouched: the macros stand after its branch.

**The exemption.** An invocation is no read when ALL hold: the macro is one of the two as <cerastes.h> defines it; its invocation record has
no parent and lies in a verified file; the text there is `NAME(N)` in no directive, N one decimal literal without suffix; no other macro's
invocation spans it; no macro that the program defined is invoked below it. Then neither the name at that place nor what the expansion reads
is reported; every other route stands (formed names too). Everything else: config_macro_read (the direct message now says the accepted form).

**Two holes found and closed in the header:** (1) a program's `__builtin_strcmp` in a namespace around the line hid the builtin: written `::__builtin_strcmp`.
(2) `-D'_GLIBCXX_DEBUG()'` turned debug mode on (vector 56 bytes) and passed the spelling test: the test now stringifies `name()`.

**Abuse programs** (edg-backend-B/abuse, 47; outcomes abuse.final.txt; all refused): config_macro_read: the line through `#define CHECK ..`,
`CHECK(x)`, ID(..), ID over lines, OPEN ID(, STR/XSTR into a static_assert message, pasted name, name from F(x), `16+0`, a macro, `_GLIBCXX_RELEASE`,
`16u`, `0x10`, a char, spliced digits, `#if`, `#ifdef`, `defined`, no arguments, `NAME PAREN`, `-DCHECK=`, a read on the same line, a second
inclusion of a header where the line is a macro's argument, `#if 0` group. program_macro_in_system_file: `#define static_assert` (after the include),
`__builtin_strcmp`, `_GLIBCXX_DEBUG _GLIBCXX_DEBUG`. annotation_macro_changed: static_assert before the include, the check redefined.
-D of the switches and of __builtin_strcmp: the driver refuses it. Front-end errors: some shapes (a21, a24b, a36).

**Pairs in cerastes:** 16 under libstdc++, 15 under libstdc++-15, libc++ 21 under libc++: verified. Wrong major, wrong library, before a library
header, `#define _GLIBCXX_DEBUG 1` in the text: exit 2, front end's own error. A wrong postcondition beside the line still fails (exit 1).
**Compilers** (compilers.txt, -std=c++11 and c++20, -Wall -Wextra -Wpedantic, no warning): g++-16, g++ 15, clang++-21 (libstdc++, libc++):
right pair accepted; wrong major, wrong library, each of the 11 switches (and DEBUG=, DEBUG(), DEBUG(x)=1) refused. Accepted, rightly:
-D_LIBCPP_ABI_VERSION=2 (__config_site redefines it to 1) and a hardening mode (no ABI switch).

**Proof:** build without warnings; --selftest 6215 ok; format --check ok; test_run_contracts 71 ok; scan.py over every C++ run of base-wt, base
binary against new: libstdc++ 14019 runs, libc++ 13856: same, but one artifact (string_src_cxx_strlen's fixture option reads only W's tree; from W
it gives its expected rejection). The scans ran before the two header edits above; no test uses the macros. Driver self-test checks added: none.

**Stated limits, new or confirmed:** a line in a skipped group is refused (no invocation); a build whose clang (only clang) is given a program's own
reserved `__builtin_strcmp` through a using-declaration or an inline namespace would run that one (cerastes, g++ and EDG use the builtin or refuse).
**Seen, not mine:** `#if "a" "b"` is an EDG internal error (#2656, also with stock cpfe): the line in `#if` ends with exit 3, not checked.
counsel: not called.

# test-mutator, report 2 (M5b s1b): the macOS `isascii` failure and the `config_read_*` family

Report 1 (`test-mutator-report-1.md`) is unchanged.

## Outcome

- `tests/annotations/negative/config_read_cpp_isascii.cpp`: line 2 is now `// mode: c++20; platform: linux`. No other line changed.
  `--check-headers` is green (11347 headers) and the test passes here (1 passed). The skip on macOS cannot be run here.
- **No other test of the family names something that only glibc defines as a macro without already being `platform: linux`.**
- **One other test should still fail on macOS, for a related reason:** `tests/scalar/negative/config_read_linux_identifier.c`
  (untagged). I did not edit it. Recommended: `// mode: c23, c++20; platform: linux` (its mode line; no `expect:` change).
- **CI run 51188309442 did not cover the family on macOS.** Only test shard 3 of 4 ran there. Shards 1, 2 and 4 are `cancelled`
  ("The job was not acquired by Runner of type hosted even after multiple attempts").

## `config_read_linux_identifier.c`

It expects `rejected exp_identifier @ L11` because `linux` expands to 1 in `int linux = 2;`. That macro is not from glibc: it is
a front-end predefine from EDG's base data. `third_party/edg/bases/docker/dev-env/clang/lib/predefined_macros.txt` has
`clang no linux 1`; the macOS bases (`bases/cmake-native/macos-{arm,x86_64}/clang`, chosen by `cmake/host-defaults.cmake`) have
no `linux` or `unix` line. So on macOS the program should parse, and the direct-read rule should then report `config_macro_read` for
`linux` (line 11, and the `return` at line 12) instead. This is from reading only: `-U linux` is refused by the driver and
`#undef linux` by `annotation_macro_changed`, so I could not emulate it here.

`config_read_linux_ifdef.c` (`#ifdef linux`) is a direct read either way, and it passed on macOS in shard 3.

## The rest of the family, by reading

- The names that are glibc's (`__GNUC_PREREQ`, `__glibc_has_builtin`, `__CONCAT` through `<sys/cdefs.h>`, `FLT_EVAL_METHOD`,
  `isascii`, and libc++'s `_LIBCPP_CLANG_VER`) appear only in tests that are now `platform: linux`. So do the tests that form
  `linux`/`unix` and expect them to expand.
- The untagged tests read listed names directly, or form them by pasting. Both routes read the program's text against the same
  list on every platform, so I expect them to hold. `fortify_if` and `config_define_operand` should not be affected by the
  driver's `-D_FORTIFY_SOURCE=0` on macOS.
- One thing reading cannot settle: the *tainted* names come from the platform's headers, which are not measured on macOS
  (record 0011 item 4). That could add an error to a pasting test there.

## How much of the family has been seen on macOS

The family is 77 files. The logs of run 51188309442 and of the other recent runs show no macOS result for 57 of them: 11 are
`platform: linux` (skipped there anyway), 46 would run and have never been observed. The older runs I read predate commit
`0d353fb0`, which added the family. A green macOS run needs shards 1, 2 and 4 too; the same gap applies to every other test in
those shards.

I read the run and job logs with `gh` (read-only); copies are in `/tmp/claude-1000/s/398352668150/scratchpad/ci/`.
I staged and committed nothing.

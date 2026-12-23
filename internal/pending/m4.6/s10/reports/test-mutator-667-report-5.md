# test-mutator-667 report 5: Audit A's pins (written; nothing run on c3/c4; base probe only)

Five new files in `tests/scalar/negative/` (`--check-headers` green, 11000 of 11000), twin `tests/scalar/config_own_macro_ifdef.c`, `mode: c23, c++20` unless noted:
1. `config_read_command_line_paste_system_cfg.c`: `verify-options: --cerastes_verify_selftest=system_fixture '-DSYSFIX_CFG=__ED ## G__'`; the system fixture header `sysfix_has_cfg.h` (`#if SYSFIX_CFG`, record 0075 item 10 (l)) reads it by value. Expected `rejected cerastes-config_macro_read @ none`.
2. `config_read_command_line_paste_concat.c` (`platform: linux`): the same with `'-DSYSFIX_CFG=__CONCAT(__ED,G__)'` after `#include <sys/cdefs.h>`. `@ none`.
3. `config_read_command_line_paste_undefined.c`: `'-DX=__OPTIM ## IZE__'`, `#if X`: `@ none` only (UNSURE whether the program's `#if X` line is also reported: first run decides, as you said).
4. `config_read_paste_defined_operator_undefined.c`: `#define D(a, b) defined(a ## b)`, `#if D(__OPTI, MIZE__)` at L8: route (b) at the `#if` line (the `#define` has parameters only). `@ L8`.
5. `config_read_paste_defined_operator_linux.c` (`platform: linux`): `#if D(li, nux)` at L8, `@ L8`. Depends on the open linux/unix question: say so in its header.
Base probe (frozen/base, one runner, 10 outcomes): the `-D` quoting and the fixture option are accepted by the driver; 1 to 4 verify (the escape); 5 reports its own postcondition error at L17 (`linux` defined under cerastes). [R: wrap_run_tests on frozen/base]

**Why the fixture and not <curses.h>** (your item 1): `scripts/ci-linux.sh` installs only gcc, g++, clang, libc++-dev, libc++abi-dev and shellcheck (line 84); `libncurses-dev` is not among them, and nothing in `ci_toolchains.toml`, bootstrap or the workflows names ncurses. It is installed on this workstation (`/usr/include/curses.h`, package `libncurses-dev`), but whether the GitHub runner image has it I cannot read from the repo ([I] it may not). So a test that includes <curses.h> could fail for lack of the header on CI. The fixture header is the same shape (a system header's own `#if` reading a non-reserved macro the program defines on the command line) and is CI-safe. If you want the real-header pin too, `libncurses-dev` must be added to ci-linux.sh's package list first (not my file).
Nothing else touched. Waiting for `frozen/c5/README` and your word.

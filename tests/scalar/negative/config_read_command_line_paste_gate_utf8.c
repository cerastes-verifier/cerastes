// expect: rejected cerastes-config_macro_read @ L10
// mode: c23, c++20; platform: linux
// verify-options: "-DY=×__CONCAT(__OPTI, MIZE__)"
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A4 (the c7 fix 2: the gate's raw runs are also split at bytes from 0x80): the command-line macro `Y` holds `__CONCAT(__OPTI, MIZE__)` glued to a U+00D7 byte pair (`×__CONCAT`: one run for a reader that does not split at 0x80, so the pasting macro `__CONCAT` of glibc's <sys/cdefs.h> was not a root and the gate stayed shut); with the split the gate is open and `__OPTIMIZE__` is formed from `__OPTI` and `MIZE__`. On c6 the program verified (the hook reached Viper), on c7 it is refused at the line of the use. `platform: linux` (glibc's <sys/cdefs.h>). No native-ok: the native compile gets no -D (and `DROP(Y)` drops the stray byte pair only in a build that has Y)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A4 (n/i6_cmdline_gate.c with n/def_y.txt: c6 REACHED-VIPER, c7 refused with config_macro_read at the use line), before the first run of this file on c7 (a hand probe on c6 and c7 with the hook gave: c6 passes, c7 `config_macro_read` at the `DROP(Y)` line): the use is a dropped argument instead of the audit's `#include XSTR(Y.h)`, which the harness cannot run (the front end stops on the unreadable file name, a catastrophic error). The test-mutator confirms or corrects the line on c7 (question 160).
#include <sys/cdefs.h>
#include <cerastes.h>
#define DROP(x)
DROP(Y)
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

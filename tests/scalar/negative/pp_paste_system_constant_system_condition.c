// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) on the route of a system file's condition that reads a macro of the program, a use `M(n)` written in the program's own list stays refused at the `#define`, while the name of the accepted constant is accepted there (the positive's `SYSFIX_CFG`)
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#define SYSFIX_CFG SYSFIX_UMAX_C(5)  // <- here
#include <sysfix_has_cfg.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SYSFIX_CFG_SEEN;
}

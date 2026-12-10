// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2 (`c ? s : t`): both arms of one sequence type, in a body and in a contract
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) pick(int c, cerastes_seq(int) s, cerastes_seq(int) t)
    CERASTES_ENSURES(r, (c != 0 && r == s) || (c == 0 && r == t))
{
  return c ? s : t;
}

CERASTES_PURE bool cond_in_contract(int c, cerastes_seq(int) s, cerastes_seq(int) t)
    CERASTES_REQUIRES(c != 0)
    CERASTES_ENSURES(r, r)
{
  return (c ? s : t) == s;
}

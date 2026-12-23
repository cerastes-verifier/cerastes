// expect: rejected cerastes-diagnostic_pragma_in_verify @ L8
// mode: c23, c++20
// twin: tests/scalar/pp_value_wraps_ok.c
// Pins: question 1021: a diagnostic pragma of the front end cannot turn the refusal of a wrapping condition off unseen: the pragma itself is refused. `h()` returns 1 in the binary; the claim 2 must not verify.
// Pre-registered from question 1021 and record 0011 item 7 (diagnostic pragmas are rejected in verified files), before the build with the new pin exists: one error, `diagnostic_pragma_in_verify`, at the marked line.
#include <cerastes.h>

#pragma diag_suppress pp_value_wraps  // <- here
#if ('a' << 25) < 0
#define V 2
#else
#define V 1
#endif

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}

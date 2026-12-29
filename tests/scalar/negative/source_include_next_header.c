// expect: rejected cerastes-ambiguous_source_text @ tests/scalar/headers/include_next_beside.h:L3
// mode: c23, c++20
// Pins: record 0011, amendment of 2026-12-28, (1): in a header of the program's (question 2142's own shape), at the directive in the header. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/scalar/source_include_next_lookalikes.c
#include <cerastes.h>
#include "../headers/include_next_beside.h"

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

// expect: rejected cerastes-ambiguous_source_text @ L7
// expect: frontend-warning include_next_in_primary_source_file @ L7
// mode: c23, c++20
// Pins: record 0011, amendment of 2026-12-28, (1): the quoted form. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/scalar/source_include_next_lookalikes.c
#include <cerastes.h>
#include_next "limits.h"  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

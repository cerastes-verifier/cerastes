// expect: rejected cerastes-ambiguous_source_text @ L7
// mode: c23, c++20
// Pins: record 0011, amendment of 2026-12-28, (1): in a skipped group too, as the other texts that item 4's reader refuses. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/scalar/source_include_next_lookalikes.c
#include <cerastes.h>
#if 0
#include_next <limits.h>  // <- here
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

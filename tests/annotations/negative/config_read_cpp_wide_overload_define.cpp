// expect: rejected cerastes-config_macro_read @ L8
// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/config_read_c_wide_overloads.c
// Pins: record 0011's amendment of 2026-12-28, item (5): for these five names a `#define` and an `#undef` are reads too (a macro of the program's can be what carries the name to a `decltype`).
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#include <cerastes.h>
#define FIND wcschr  // <- here
#undef wmemchr  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

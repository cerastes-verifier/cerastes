// expect: error postcondition @ L14
// mode: c23
// twin: tests/annotations/config_read_c_wide_overloads.c
// Pins: record 0011's amendment of 2026-12-28, item (5): the claim of the positive rests on the arm that every build takes (`FIND` is defined): the claim of the other arm is false.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#include <wchar.h>
#include <cerastes.h>
#define FIND wcschr

int arm(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef FIND
  return 1;
#else
  return 2;
#endif
}

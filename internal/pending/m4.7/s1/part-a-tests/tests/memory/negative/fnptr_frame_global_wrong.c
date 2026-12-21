// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_frame_global.c
// Pins: record 0076 item 5, 6: the global holds what the caller wrote
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int g = 0;

int keep(void (*op)(void))
    CERASTES_REQUIRES(op != NULL && cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 4)
{
  g = 3;
  op();
  return g;  // <- here
}

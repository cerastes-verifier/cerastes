// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_frame_memory.c
// Pins: record 0076 item 5, 6: the cell holds what the caller wrote, not another value
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void keep(void (*op)(void), int *p)
    CERASTES_REQUIRES(op != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 6)
{
  *p = 5;
  op();
}  // <- here

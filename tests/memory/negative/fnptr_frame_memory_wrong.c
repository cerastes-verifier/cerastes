// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_frame_memory.c
// Pins: record 0076 item 5, 6: the cell holds what the caller wrote, not another value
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

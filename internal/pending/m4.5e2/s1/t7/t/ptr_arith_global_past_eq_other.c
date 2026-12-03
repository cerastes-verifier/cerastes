// expect: error pointer-comparison @ L14
// mode: c23
// c-only: C++'s front end folds the whole comparison &g + 1 == &h to an integer constant, which keeps today's rejection (record 0065 item 2, question 477: M8; its C++ program is global_address_arith_cpp.cpp, which keeps its row)
// twin: tests/memory/ptr_arith_global.c
// Pins: 0041 item 6 (audit B2) and 0065 item 2 (Flips A: the program of the retired pin global_address_arith_cpp.cpp, in C): in C the front end does not fold &g + 1 == &h, so the original expression is encoded: a one-past-the-end pointer may equal the next object, reported as pointer-comparison (edg-backend report 7: probe p1b_addr_const.c, c23, verified to pointer-comparison at the comparison)
// Pre-registered from record 0065 item 2 and edg-backend's report 7, before any run on the joined build
#include <cerastes.h>

static int g = 0;
static int h = 0;

int main(void)
{
  if (&g + 1 == &h) {  // <- here
    return 1;
  }
  return 0;
}

// expect: error pointer-comparison @ L13
// mode: c++20
// twin: tests/memory/global_unnamed_namespace.cpp
// Pins: 0041 item 6 (audit B2) and 0065 item 2 (Flips A: the program of the retired pin global_address_arith_cpp.cpp): the front end folds &g + 1 == &h to false, though a one-past-the-end pointer may equal the next object: the original expression is encoded and reported as pointer-comparison
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

static int g = 0;
static int h = 0;

int main()
{
  if (&g + 1 == &h) {  // <- here
    return 1;
  }
  return 0;
}

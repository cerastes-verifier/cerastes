// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/memory/global_unnamed_namespace.cpp
// Pins: 0041 item 6 (audit B2): the front end folds &g + 1 == &h to false, though a one-past-the-end pointer may equal the next object: C++ folds the WHOLE comparison to an integer constant, whose original expression is read where pointer arithmetic stays closed, so it keeps today's rejection (M8, record 0065 item 2, question 478; in C the comparison is not folded and is tests/memory/negative/ptr_arith_global_past_eq_other.c's pointer-comparison)
#include <cerastes.h>

static int g = 0;
static int h = 0;

int main()
{
  if (&g + 1 == &h) {
    return 1;
  }
  return 0;
}

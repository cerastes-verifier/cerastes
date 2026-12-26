// expect: rejected cerastes-unsupported_expression @ L11
// expect: frontend-warning bad_return_value_type @ L11
// c-only: C++ accepts this conversion (qualification conversion, ptrptr_const_both.cpp); C's front end only warns for a `return`, so the encoder is what refuses it
// twin: tests/memory/ptrptr_const_middle.c
// Pins: 0040 item 2 (P62 H2): an int ** returned as a const int *const * is refused by the encoder beside EDG's warning #120: since the merged fork, the initializer and argument forms are the front end's own errors (reject_qualified_pointer_{init,arg}.c), so this is the test of the encoder's refusal
// Pre-registered from record 0040 item 2 and M5b's Audit C before the test's first run
#include <cerastes.h>

const int *const *view(int **pp)
{
  return pp;
}

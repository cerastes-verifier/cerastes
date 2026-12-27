// expect: rejected cerastes-unsupported_expression @ L8
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): a name in a skipped group counts (the check reads the text)
#include <cerastes.h>

#if 0
__remove_pointer(int*) never;  // <- here
#endif

int f(void)
{
  return 0;
}

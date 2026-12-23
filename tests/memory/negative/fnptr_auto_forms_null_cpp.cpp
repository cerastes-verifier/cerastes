// expect: error null-dereference @ L11
// twin: tests/memory/fnptr_auto_forms_cpp.cpp
// Pins: record 0076 item 6: a `const auto` local may be null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int use(int (*q)(int))
{
  const auto a = q;
  return a(1);  // <- here
}

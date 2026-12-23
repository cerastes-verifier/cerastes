// expect: error check @ L12
// twin: tests/memory/fnptr_auto_cpp.cpp
// Pins: record 0076 item 2: an `auto` local holds the value it was initialized with
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

bool plain_auto(int (*f)(int))
{

  auto g = f;
  CERASTES_CHECK(g != f);  // <- here
  return g != nullptr;
}

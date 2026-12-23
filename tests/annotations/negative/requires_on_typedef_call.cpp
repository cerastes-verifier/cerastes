// expect: error precondition @ L12
// twin: tests/annotations/requires_on_typedef.cpp
// Pins: record 0076 item 6: a call through a pointer of the type breaks the typedef's `requires` by one
#include <cerastes.h>
#include <cstddef>

typedef int half(int x) CERASTES_REQUIRES(x >= 0);

int use(half *h)
    CERASTES_REQUIRES(h != nullptr)
{
  return h(-1);  // <- here
}

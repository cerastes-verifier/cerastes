// expect: error postcondition @ L15
// mode: c++20
// twin: tests/memory/struct_array_temporary_sizeof.cpp
// Pins: M5b's question 1605: the value of the `sizeof` is the array's, not one element's
// Pre-registered from records 0044 item 6 and 0063 item 14 before the test's first run. CORRECTED after the first run (question 160): `r == sizeof(int)` added a `conversion` row of its own; it says 4 now
#include <cerastes.h>

struct T {
  int a[2];
};

int width(void)
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(T{{4, 5}}.a);
}

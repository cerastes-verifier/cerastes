// expect: rejected cerastes-unsupported_expression @ L15
// mode: c++20
// twin: tests/memory/struct_array_temporary_element.cpp
// Pins: M5b's question 1605: a pointer to the array of a braced temporary dangles at the end of the full-expression and stays refused
// Pre-registered before the test's first run; the tag is a prediction (correct by question 160), the rejection and the line are not
#include <cerastes.h>

struct T {
  int a[2];
};

int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  int *p = T{{4, 5}}.a;
  return *p;
}

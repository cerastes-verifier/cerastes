// expect: error check @ L11
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: the twin: an accepted bound has its value: the size of the element, not of the row
#include <cerastes.h>

int under_sizeof()
    CERASTES_ENSURES(r, r == 4)
{
  int element = (int)sizeof(((int (*)[3 + 4])0)[0][0]);
  // the row holds seven of them
  CERASTES_CHECK(element == 28);  // <- here
  return element;
}

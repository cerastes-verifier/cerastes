// expect: rejected cerastes-side_effect_not_evaluated @ L10
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4 with question 2019: the same call under `sizeof` outside the size of an array stays refused (record 0020 item 5): the answer to 2019 is for bounds only
#include <cerastes.h>
int one(int k);

int f()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(one(1));  // <- here
}

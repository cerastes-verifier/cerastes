// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's function without a contract takes by value a structure that the header defines
#include "headers/own_text_structure_by_value_header.h"

int widget_get(struct widget v)
{
  return v.n;
}

int main(void)
{
  struct widget v = {3};
  [[maybe_unused]] int got = widget_get(v);
  CERASTES_CHECK(v.n == 3);
  return 0;
}

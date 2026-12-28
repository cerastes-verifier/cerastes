// mode: c23, c++20
#include "../headers/own_text_structure_by_value_type.h"

struct widget {
  long a;
  long b;
};

int main(void)
{
  struct widget v = {5, 6};
  widget_take_fn *f = widget_taker();
  int x = f(v, 3);
  CERASTES_CHECK(x == 3);
  return x == 3 ? 0 : 1;
}

// mode: c23, c++20
#include "../headers/own_text_structure_function_typedef.h"

struct widget {
  long a;
  long b;
  long c;
};

widget_fn *widget_pick(void)
    CERASTES_ENSURES(r, r != nullptr);

int main(void)
{
  widget_fn *f = widget_pick();
  struct widget v = {7, 7, 7};
  f(v);
  return 0;
}

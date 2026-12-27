// mode: c++20
#include "../headers/own_text_structure_by_value_class.h"

struct widget {
  long a;
  long b;
};

int main()
{
  widget v = {5, 6};
  int x = widget_take(v, 3);
  CERASTES_CHECK(x == 3);
  return x == 3 ? 0 : 1;
}

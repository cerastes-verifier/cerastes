// mode: c23, c++20
#include "../headers/own_text_structure_range.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v[3] = {{1}, {2}, {3}};
  widget_clear(v, 2);
  CERASTES_CHECK(v[2].n == 3);
  return v[2].n == 3 ? 0 : 1;
}

// mode: c23, c++20
#include "../headers/own_text_structure_owning_count_param.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v[4] = {{0}, {0}, {0}, {7}};
  widget_drop_all(2, v);
  CERASTES_CHECK(v[3].n == 7);
  return v[3].n == 7 ? 0 : 1;
}

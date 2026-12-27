// mode: c23, c++20
#include "../headers/own_text_structure_owning_param.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v[2] = {{0}, {7}};
  widget_drop(&v[0]);
  CERASTES_CHECK(v[1].n == 7);
  return v[1].n == 7 ? 0 : 1;
}

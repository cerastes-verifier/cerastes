// mode: c23
#include "../headers/own_text_structure_typedef.h"

struct widget {
  int n;
};

int main(void)
{
  widget_t v[2] = {{0}, {7}};
  widget_set(&v[0], 1);
  CERASTES_CHECK(v[1].n == 7);
  return v[1].n == 7 ? 0 : 1;
}

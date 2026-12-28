// calls the function; its structure has one member
#include "widget.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v[2] = {{0}, {7}};
  widget_set(&v[0], 1);
  CERASTES_CHECK(v[1].n == 7);
  return v[1].n == 7 ? 0 : 1;
}

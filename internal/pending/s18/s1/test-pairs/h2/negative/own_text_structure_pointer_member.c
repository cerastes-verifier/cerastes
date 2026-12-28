// mode: c23, c++20
#include "../headers/own_text_structure_pointer_member.h"

struct widget {
  long a;
  long b;
  long c;
};

void ops_set(struct widget_ops *o)
    CERASTES_REQUIRES(cerastes_owns(o->f))
    CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr);

int main(void)
{
  struct widget_ops o = {nullptr};
  ops_set(&o);
  struct widget v = {7, 7, 7};
  o.f(v);
  return 0;
}

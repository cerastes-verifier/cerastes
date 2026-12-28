// mode: c23, c++20
#include "../headers/own_text_structure_by_value_member.h"

struct widget {
  int n;
};

static struct widget make_one(int k)
{
  struct widget v = {k};
  return v;
}

int main(void)
{
  struct widget_ops o = {make_one};
  ops_fill(&o);
  struct widget v = o.make(3);
  [[maybe_unused]] int x = v.n;
  return 0;
}

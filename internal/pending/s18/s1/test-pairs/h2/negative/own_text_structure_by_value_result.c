// mode: c23, c++20
#include "../headers/own_text_structure_by_value_result.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget v = widget_make(3);
  [[maybe_unused]] int x = v.n;
  return 0;
}

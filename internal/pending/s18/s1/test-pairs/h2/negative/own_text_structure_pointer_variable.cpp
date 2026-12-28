// mode: c++20
#include "../headers/own_text_structure_pointer_variable.h"

struct widget {
  long a;
  long b;
  long c;
};

void hook_set(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_widget_hook))
    CERASTES_ENSURES(cerastes_owns(own_text_widget_hook) && own_text_widget_hook != nullptr);

int main()
{
  hook_set();
  struct widget v = {7, 7, 7};
  own_text_widget_hook(v);
  return 0;
}

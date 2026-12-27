// mode: c++20
#include "../headers/own_text_structure_noreturn_class.h"

struct widget {
  long a;
  long b;
  long c;
};

int main()
{
  widget v{7, 7, 7};
  widget_die(v);
}

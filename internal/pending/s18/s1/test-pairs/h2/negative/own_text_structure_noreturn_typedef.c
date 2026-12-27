// mode: c23, c++20
#include "../headers/own_text_structure_noreturn_typedef.h"

struct widget {
  long a;
  long b;
  long c;
};

int main(void)
{
  struct widget v = {7, 7, 7};
  widget_die(v);
}

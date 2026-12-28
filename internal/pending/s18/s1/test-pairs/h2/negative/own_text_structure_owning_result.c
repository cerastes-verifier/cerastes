// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_structure_owning_result.h"

struct widget {
  int n;
  int m;
  int extra;
};

int main(void)
{
  struct widget *p = widget_new();
  if (p == NULL)
  {
    return 0;
  }
  p->extra = 1;
  free(p);
  return 0;
}

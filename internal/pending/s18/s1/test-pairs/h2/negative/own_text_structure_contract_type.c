// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_structure_contract_type.h"

struct widget {
  int n;
};

int main(void)
{
  struct widget *p = (struct widget *)malloc(sizeof(struct widget));
  if (p == NULL)
  {
    return 0;
  }
  p->n = 0;
  widget_fn *set = widget_setter();
  set(p);
  free(p);
  return 0;
}

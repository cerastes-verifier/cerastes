// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_structure_global.h"

struct widget {
  int n;
};

struct widget *own_text_global CERASTES_OWNING;

int main(void)
{
  own_text_global = (struct widget *)malloc(sizeof(struct widget));
  if (own_text_global != NULL)
  {
    own_text_global->n = 0;
  }
  global_keep();
  free(own_text_global);
  own_text_global = NULL;
  return 0;
}

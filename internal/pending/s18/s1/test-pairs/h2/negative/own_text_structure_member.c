// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_structure_member.h"

struct widget {
  int n;
};

int main(void)
{
  struct handle *h = (struct handle *)malloc(sizeof(struct handle));
  struct widget *w = (struct widget *)malloc(sizeof(struct widget));
  if (h == NULL || w == NULL)
  {
    free(h);
    free(w);
    return 0;
  }
  w->n = 0;
  h->in = w;
  handle_set(h, 1);
  free(h->in);
  free(h);
  return 0;
}

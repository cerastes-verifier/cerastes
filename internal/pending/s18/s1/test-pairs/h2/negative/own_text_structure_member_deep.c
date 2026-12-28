// mode: c23, c++20
#include <stdlib.h>
#include "../headers/own_text_structure_member_deep.h"

struct widget {
  int n;
};

int main(void)
{
  struct handle *h = (struct handle *)malloc(sizeof(struct handle));
  struct mid *q = (struct mid *)malloc(sizeof(struct mid));
  struct widget *w = (struct widget *)malloc(sizeof(struct widget));
  if (h == NULL || q == NULL || w == NULL)
  {
    free(h);
    free(q);
    free(w);
    return 0;
  }
  w->n = 0;
  q->in = w;
  h->mid = q;
  handle_set(h, 1);
  free(h->mid->in);
  free(h->mid);
  free(h);
  return 0;
}

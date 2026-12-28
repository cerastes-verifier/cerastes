// defines the function; its structure has two members
#include "widget.h"

struct widget {
  int n;
  int m;
};

void widget_set(struct widget *w, int k)
{
  w->n = k;
  w->m = k;
}

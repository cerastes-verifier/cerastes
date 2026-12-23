#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ops { unop tab[2]; };
int main(void)
{
  struct ops *p = malloc(sizeof(struct ops));
  if (p == NULL) { return 0; }
  p->tab[0] = inc;
  int r = p->tab[1] != NULL; // wrong: never written
  free(p);
  return r;
}

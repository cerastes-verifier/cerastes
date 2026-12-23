#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int main(void)
{
  unop *p = malloc(sizeof(unop));
  if (p == NULL) { return 0; }
  *p = inc;
  int r = p[1] != NULL; // wrong: one cell
  free(p);
  return r;
}

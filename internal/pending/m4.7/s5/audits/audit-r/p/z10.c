#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int main(void)
{
  unop *p = realloc(NULL, 2 * sizeof(unop));
  if (p == NULL) { return 0; }
  p[1] = inc;
  free(p);
  return 0;
}

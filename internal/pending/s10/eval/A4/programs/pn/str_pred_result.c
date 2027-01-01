#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static int last(int n, int *p CERASTES_OWNING_N(n))
    CERASTES_REQUIRES(n >= 1)
{
  int r = 0;
  if (p != NULL) {
    r = p[n - 1];
  }
  free(p);
  return r;
}

struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}
int main(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    return 0;
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  char *b = (char *)malloc(4);
  if (b != NULL) {
    strcpy(b, "abc");
    b[3] = 100;
    size_t n = strlen(b);
    free(b);
    if (n != 4) {
      abort();
    }
  }
  CERASTES_UNFOLD(cell(c));
  free(c);
  return 0;
}

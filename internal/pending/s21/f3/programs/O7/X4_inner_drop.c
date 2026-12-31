#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
static void sink(int *p)
  CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{ free(p); }
static void eat(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
{ (void)p; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  if (a.b->x != NULL) { *a.b->x = 1; }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { int *q = a.b->x; free(q); a.b->x = NULL; } int j = 0; CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) { if (a.b != NULL && j == 1) { a.b = NULL; } j = j + 1; }
    z = i;
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); } free(a.b); a.b = NULL;
  return 0;
}

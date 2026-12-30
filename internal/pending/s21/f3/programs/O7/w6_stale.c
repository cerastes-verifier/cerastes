#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  touch(&z);
  if (a.b != NULL) { a.b->k = 7; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(a.b); a.b = (struct leaf *)calloc(1, sizeof(struct leaf)); if (a.b != NULL) { a.b->k = 9; } }
    z = i;
    i = i + 1;
  }
  if (a.b != NULL) { int k = a.b->k; CERASTES_CHECK(k == 7); } free(a.b); a.b = NULL;
  return 0;
}

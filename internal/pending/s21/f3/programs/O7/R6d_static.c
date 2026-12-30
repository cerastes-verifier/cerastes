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
  static struct mid s;
  s.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (s.b != NULL) { s.b->x = (int *)malloc(sizeof(int)); free(s.b->x); }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(s.b); s.b = NULL; }
    z = i;
    i = i + 1;
  }
  free(s.b);
  s.b = NULL;
  
  return 0;
}

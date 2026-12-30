#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
#include <string.h>
struct nleaf { int *x CERASTES_OWNING; unsigned char t[4]; unsigned char c; };
struct nmid { struct nleaf *b CERASTES_OWNING; int m; };
int main(void)
{
  struct nmid a = { NULL, 0 };
  a.b = (struct nleaf *)calloc(1, sizeof(struct nleaf));
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { memset(a.b->t, i, 4); memset(&a.b->c, 7, 1); }
    z = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}

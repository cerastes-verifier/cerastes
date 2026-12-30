#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int f(int n)
  CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct mid *result CERASTES_OWNING = NULL;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 10)
  CERASTES_INVARIANT(result == NULL)
  CERASTES_DECREASES(10 - i)
  for (i = 0; i < 10; ++i) {
    if (i == n) { result = v; v = NULL; break; }
  }
  if (result != NULL) { free(result->b); free(result); }
  if (v != NULL) { free(v->b); free(v); }
  return 0;
}
int main(void) { return f(4); }

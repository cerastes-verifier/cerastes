#include <cerastes.h>
#include <stddef.h>
struct N {
  struct N *next;
  int v;
};
int has_next(struct N *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(r, cerastes_owns(*n) && (r != 0) == (n->next != NULL))
{
  CERASTES_CHECK(n->next == NULL || n->next != NULL);
  return n->next != NULL;
}

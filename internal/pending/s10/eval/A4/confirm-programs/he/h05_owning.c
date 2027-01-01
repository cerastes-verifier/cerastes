#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct on {
  CERASTES_OWNING struct on *next;
  int value;
};
void dispose(struct on *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  if (n != NULL) {
    struct on *t = n->next;
    free(n);
    dispose(t);
  }
}
struct on *result_bad(struct on *n, int keep)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return keep > 2 ? NULL : n;
}
// the tail is cut off and only the head comes back
void cut_bad(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(n))
{
  n->next = NULL;
}
void cut_ok(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(n))
{
  dispose(n->next);
  n->next = NULL;
}
int main(void)
{
  return 0;
}

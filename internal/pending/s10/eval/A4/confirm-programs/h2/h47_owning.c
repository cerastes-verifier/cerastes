#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct on {
  CERASTES_OWNING struct on *next;
  int value;
};
void renew(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(n))
{
  if (n->next != NULL) {
    struct on *t = n->next;
    n->next = t->next;
    free(t);
  }
}
// the address of the second node's member outlives a call that may free that node
int stale_bad(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  struct on *m = n->next;
  CERASTES_UNFOLD(cerastes_owns_block(m));
  int *v = &m->value;
  m->value = 3;
  CERASTES_FOLD(cerastes_owns_block(m));
  renew(n);
  return *v;
}
int fresh_ok(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n))
{
  renew(n);
  if (n->next == NULL) {
    return 0;
  }
  struct on *m = n->next;
  CERASTES_UNFOLD(cerastes_owns_block(m));
  int *v = &m->value;
  m->value = 3;
  return *v;
}
// the head is freed, its member's address is kept
int head_bad(struct on *n)
    CERASTES_REQUIRES(cerastes_owns_block(n) && n->next == NULL)
{
  int *v = &n->value;
  free(n);
  return *v;
}
int main(void)
{
  return 0;
}

// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/own_via_cond_if_writes.c
// Pins: LISTED LIMIT (0073 item 19, 'Not built'): a condition over a local that the statement writes (`have = have && ...`) is dropped; a correct program, `permission` at the written `CERASTES_UNFOLD`
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int read_written(struct node *o, struct node *p, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  int taken = have;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  have = have && n->next->value > 0;
  int v = have;
  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (taken) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

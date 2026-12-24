// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a chain read behind a flag while the link is unset when the flag is false, with another held list handed over afterwards: the guarded `unfold` of the unset link must not lose it
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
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

void probe_unset(struct node *other, int have)
    CERASTES_REQUIRES(other == NULL || cerastes_owns_block(other))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  if (have && n->next->value > 0) {
    n->value = 2;
  }
  nodes_dispose(other);
  if (have) {
    nodes_dispose(n);
  } else {
    free(n);
  }
}

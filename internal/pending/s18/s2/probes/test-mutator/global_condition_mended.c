#include <cerastes.h>
#include <stdlib.h>

int g_have;

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int global_flag(void)
    CERASTES_REQUIRES(cerastes_reads(g_have))
    CERASTES_ENSURES(r, cerastes_reads(g_have))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = NULL;
  if (g_have != 0) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  struct node *q = (struct node *)malloc(sizeof(struct node));
  if (q == NULL) {
    abort();
  }
  q->next = NULL;
  q->value = 7;
  CERASTES_FOLD(cerastes_owns_block(q));
  int h = g_have;
  int v = h != 0 && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(q));
  free(q);
  if (g_have != 0) {
    free(m);
  }
  free(n);
  return v;
}

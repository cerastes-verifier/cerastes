// spike (S18 planning): the ROOT face of question 1210: a node variable freed under !have, read under have
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_behind_flag(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 2;
  if (!have) {
    free(m);
  }
  int v = 0;
  if (have) { v = m->value > 0; }
  CERASTES_UNFOLD(cerastes_owns_block(o));  // L24
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(m);
  }
  return v;
}

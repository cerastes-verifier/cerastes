// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19 (question 1210): a link that is written only under a flag and read under the same flag, then a written `CERASTES_UNFOLD` of another
// list: the read's `unfold` stands under the flag, so where the flag is false `o` stays closed, whatever value the unset link has (a correct program that
// verified before S13 and was `permission` from S13 to item 19)
// The one approved change of an expect line in S18 (question 1703); the file left `negative/`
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
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  int v = have && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(m);
  }
  free(n);
  return v;
}

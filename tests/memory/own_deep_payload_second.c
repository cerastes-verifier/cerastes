// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 over a payload: the second node's record is freed and its member cleared; the nested fold of the second node takes the null payload
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct rec {
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *data;
};

void clear_second_record(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL) {
    struct rec *d = m->data;
    free(d);
    m->data = NULL;
  }
}

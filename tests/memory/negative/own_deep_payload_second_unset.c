// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_second.c
// Pins: 0073 item 17, the nested payload flag row: the second node's record is replaced by one whose `id` was never written
#include <cerastes.h>
#include <stdlib.h>

struct rec {
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *data;
};

void second_record(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL) {
    struct rec *d = (struct rec *)malloc(sizeof(struct rec));
    if (d == NULL) {
      abort();
    }
    free(m->data);
    m->data = d;
  }
}  // <- here

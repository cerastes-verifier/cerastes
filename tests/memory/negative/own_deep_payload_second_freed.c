// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_second.c
// Pins: the record is freed and `m->data` keeps pointing to it: the nested fold of `m` reports the payload's block row
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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
  }
}  // <- here

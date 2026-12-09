// expect: error uninitialized @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_result_push.c
// Pins: 0073 item 5 for a list (the result's fold on demand): `nodes_push` never writes `value`: the fold on demand's block row at the return is the single `uninitialized`
// Pre-registered from record 0073 item 5, before any run; one error (UNSURE: category as own_list_create_value_unset.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_push(struct node *n, int value)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  (void)value;
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  return m;  // <- here
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5, the nested blocks before the step, in a list of lists: the walk stores a written record into the first item of each node's own list, a node below the passed one, which is closed before the step (the tree form is tests/long/memory/own_walk_child_payload_set.c)
// Registered from record 0077 (S14) when the slow tree walks were made smaller, after a timing run in c23
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int x;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct record *rec;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct item *items;
};

void nodes_fill_first(struct node *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (t->items != NULL && t->items->rec == NULL) {
      struct record *r = (struct record *)malloc(sizeof(struct record));
      if (r == NULL) {
        abort();
      }
      r->x = 0;
      t->items->rec = r;
    }
    t = t->next;
  }
}

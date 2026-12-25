// expect: error leak @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_items_fill_first.c
// Pins: 0077 item 5, the nested blocks before the step: the first item of the passed node holds a record without a written value
// Registered from record 0077 (S14) when the slow tree walks were made smaller: the category written before its first run, on the line the program marks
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
      t->items->rec = r;
    }
    t = t->next;
  }  // <- here
}

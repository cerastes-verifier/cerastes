// expect: error leak @ L58
// mode: c23, c++20
// twin: tests/memory/own_payload_two_dispose.c
// Pins: 0073 item 12 (each payload's token is its own): the loop frees `a` but not `b`: the second record's token is held at the end of an iteration: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 12, one error at the body's closing brace . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry2 {
  CERASTES_OWNING struct entry2 *next;
  CERASTES_OWNING struct record *a;
  CERASTES_OWNING struct record *b;
  int key;
};

struct entry2 *entry2_push(struct entry2 *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry2 *e = (struct entry2 *)malloc(sizeof(struct entry2));
  if (e == NULL) {
    abort();
  }
  struct record *ra = (struct record *)malloc(sizeof(struct record));
  if (ra == NULL) {
    abort();
  }
  ra->id = 1;
  ra->score = 2;
  struct record *rb = (struct record *)malloc(sizeof(struct record));
  if (rb == NULL) {
    abort();
  }
  rb->id = 3;
  rb->score = 4;
  e->next = rest;
  e->a = ra;
  e->b = rb;
  e->key = key;
  return e;
}

void entries2_dispose(struct entry2 *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry2 *next = e->next;
    struct record *a = e->a;
    free(a);
    free(e);
    e = next;
  }  // <- here
}

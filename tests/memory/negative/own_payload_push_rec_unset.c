// expect: error uninitialized @ L32
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 items 2 and 8 (the payload member holds no value): `entry_push` allocates no record and never writes `e->rec`: the fold on demand at the `return` reports the member's flag row (`uninitialized`) and the payload rows under `e->rec != null` (`permission`: the token of a block it cannot name is not held): one cause, two errors at the `return`, the pattern of own_nodes_folder_new_items_unset.c for a link
// Pre-registered from record 0073 items 2 and 8 and own_nodes_folder_new_items_unset.c's pattern, two errors at the `return` (UNSURE: the second error may not appear or may carry another category: the first run decides), before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  int key;
};

struct entry *entry_push(struct entry *rest, int key, int id)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  (void)id;
  e->next = rest;
  e->key = key;
  return e;  // <- here
}

// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/own_payload_store.c
// Pins: 0073 items 7 and 12 (the store overwrites the member; the old block is a top-level token): the old record is not freed before `e->rec = rec`: its token is held at the end and nothing covers it: one `leak` at the closing brace
// Pre-registered from record 0073 items 7 and 12, one error at the closing brace (UNSURE: that the overwrite itself reports nothing) . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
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

void entry_replace_rec(struct entry *e, int id)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(e == NULL || cerastes_owns_block(e))
{
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  rec->score = 0;
  e->rec = rec;
}  // <- here

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2, 7 and 8 (port.md (E)'s `entry_push`): a node `entry` with one link and a PAYLOAD `rec` (a plain structure: one pointee, no owning member): its predicate holds the record's block clause beside the link; the store `e->rec = rec` is 0055 item 4's (a block the function holds); at `return e;` the fold on demand runs the payload's rows (the whole allocation, offset 0, liveness, every cell has a value) after the link's rows; `rest` is NULL or an entry list at the contract
// Pre-registered from record 0073 items 1, 2, 7, 8 and S59 (p) (s59_p_records.vpr: `entry_push` verifies), before any run, before any run; verifies in both modes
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
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  rec->score = 0;
  e->next = rest;
  e->rec = rec;
  e->key = key;
  return e;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 6 and 12 (port.md (E)'s `entry_pop`): after the inserted `unfold` of `e` (the first dereference) the record's block is at top level, so `free(rec)` finds the whole allocation (the payload clause's token, liveness and cells); `rec` may be NULL (the clause is guarded), which `free` allows; the node is freed, its link `next` is returned as the rest, an instance over the result
// Pre-registered from record 0073 items 2, 6, 12 and S59 (p) (s59_p_records.vpr: `entry_pop` verifies), before any run, before any run; verifies in both modes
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

struct entry *entry_pop(struct entry *e)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct entry *next = e->next;
  struct record *rec = e->rec;
  free(rec);
  free(e);
  return next;
}

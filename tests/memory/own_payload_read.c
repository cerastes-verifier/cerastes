// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2 and 6 (the payload's cells are at top level after the inserted `unfold`): `entry_score` loads `e->rec` and reads `rec->score` when the record exists; the early `return 0` and the last `return` both fold the node back on demand with the payload rows
// Pre-registered from record 0073 items 2 and 6, before any run, before any run; verifies in both modes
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

int entry_score(struct entry *e)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(r, e == NULL || cerastes_owns_block(e))
{
  struct record *rec = e->rec;
  if (rec == NULL) {
    return 0;
  }
  return rec->score;
}

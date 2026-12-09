// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 7 (a store into a payload member is 0055 item 4's, unchanged): after the inserted `unfold` of `e` the function frees the old record and stores a new one (a block it holds and wrote) into `e->rec`; the fold on demand at the end runs the payload's rows over the new record
// Pre-registered from record 0073 items 7 and 8 and 0055 item 4, before any run, before any run; verifies in both modes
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
  struct record *old = e->rec;
  free(old);
  e->rec = rec;
}

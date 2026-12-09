// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 6, 8, 10 and 12 (port.md (E)'s `entries_dispose`, S59 (p): the loop works, no recursion needed): a predicate loop over an entry list whose body declares `next` and `rec`: after the inserted `unfold` of `e` the record's block is at top level; the loop frees the record and then the entry; the entry and the back edge fold on demand (no-ops here); the measure is implied (the instance over `e`); the payload's token inside an instance is accounted for by that instance alone and the loop's back-edge token row finds nothing left
// Pre-registered from record 0073 items 2, 6, 8, 10, 12 and S59 (p) (`entries_dispose` verifies, the loop with `decreases PL(e)`), before any run, before any run; verifies in both modes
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

void entries_dispose(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(e);
    e = next;
  }
}

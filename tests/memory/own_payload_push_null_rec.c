// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (a null payload): `entry_push_bare` stores NULL into `e->rec`: the payload clause is guarded by `p.rec != null ==>`, so a node with no record folds with no payload rows and the fold on demand at the `return` needs no record; two null payloads of a program would not hold one cell twice (the liveness `acc` always sits under `!= null`)
// Pre-registered from record 0073 items 1, 2 and 8, the payload clause's guard (cycles.md trap 1), before any run, before any run; verifies in both modes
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

struct entry *entry_push_bare(struct entry *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  e->next = rest;
  e->rec = NULL;
  e->key = key;
  return e;
}

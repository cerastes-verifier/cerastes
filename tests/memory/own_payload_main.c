// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 6, 8, 10 and 12 over port.md (E) without the shelves (the three functions of the consumer and `main`): two pushes, a pop and the dispose; `entry_push` and `entry_pop` hand an instance over a result, the caller opens `e` for no one (a call with an argument of the held list: the fold on demand over `e` runs the payload rows), the record of the popped entry is freed inside `entry_pop`
// Pre-registered from record 0073 items 2, 6, 8, 10, 12 and S59 (p) (s59_p_records.vpr: the whole program verifies), before any run, before any run; verifies in both modes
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

int main(void)
{
  struct entry *e = NULL;
  e = entry_push(e, 1, 10);
  e = entry_push(e, 2, 20);
  e = entry_pop(e);
  entries_dispose(e);
  return 0;
}

// expect: error permission @ L62
// mode: c23, c++20
// twin: tests/memory/own_payload_two_lists.c
// Pins: 0073 items 8 and 12 (a block cannot be held twice: the token of the record is accounted for by one instance): `b`'s own record is freed and `b->rec` is made the record of `a` (the store passes 0055 item 4: the function holds that block after `a`'s `unfold`); `entries_dispose(a)` consumes the record, so the fold on demand over `b` at the second call fails the payload's token row: one `permission` at the second call (S59 (p) twin s59_p_shared_record_fail.vpr: the payload's token row at the second hand-over)
// Pre-registered from record 0073 items 8 and 12 and S59 (p), one error at the second `entries_dispose` (UNSURE: the category of the payload's token row at a call, `permission`, and that `termination` is not reported with it), before any run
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
  struct entry *a = entry_push(NULL, 1, 10);
  struct entry *b = entry_push(NULL, 2, 20);
  struct record *r = a->rec;
  struct record *old = b->rec;
  free(old);
  b->rec = r;
  entries_dispose(a);
  entries_dispose(b);  // <- here
  return 0;
}

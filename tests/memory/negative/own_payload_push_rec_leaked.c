// expect: error leak @ L38
// mode: c23, c++20
// twin: tests/memory/own_payload_push_null_rec.c
// Pins: 0073 items 8 and 12 (an open node's payload is a top-level token): `entry_push` allocates a record and stores NULL into `e->rec` instead: the record's block is still held at the function's end and the leak row exempts only the returned value: one `leak` at the closing brace (the twin of the null-payload positive: the same push with no record verifies)
// Pre-registered from record 0073 items 8 and 12, one error: `leak` at the closing brace, before any run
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
  e->rec = NULL;
  e->key = key;
  return e;
}  // <- here

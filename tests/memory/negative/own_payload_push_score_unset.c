// expect: error uninitialized @ L36
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 8 (the payload's rows: every cell has a value): `entry_push` never writes the record's `score`: the fold on demand at the `return` reports that cell's flag row (`uninitialized`), one cause (S59 (p) twin s59_p_record_unwritten_fail.vpr: the payload's cell value row alone)
// Pre-registered from record 0073 item 8 and S59 (p), one error at the `return` (UNSURE: the line is the `return`, and that no second error follows), before any run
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
  e->next = rest;
  e->rec = rec;
  e->key = key;
  return e;  // <- here
}

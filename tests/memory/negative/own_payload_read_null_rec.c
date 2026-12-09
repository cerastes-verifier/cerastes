// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/own_payload_read.c
// Pins: 0073 item 2 (the payload clause is guarded: an entry may own no record): `entry_score` reads `rec->score` without the null test: one `null-dereference` at the read
// Pre-registered from record 0073 item 2, one error at the read (UNSURE: the category and the line: the read of the loaded pointer's member), before any run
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
  return rec->score;  // <- here
}

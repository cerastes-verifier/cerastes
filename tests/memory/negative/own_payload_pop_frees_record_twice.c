// expect: error invalid-free @ L27
// mode: c23, c++20
// twin: tests/memory/own_payload_pop.c
// Pins: 0073 items 6 and 12 (the record's block is at top level after the unfold; `free` takes it): `free(rec)` twice in `entry_pop`: the second `free` finds neither token nor cells: one `invalid-free` at the second `free`
// Pre-registered from record 0073 items 6 and 12 and own_list_loop_dispose_double_free.c's pattern, one error at the second `free(rec)` (UNSURE: that no second row at the same line follows), before any run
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
  free(rec);  // <- here
  free(e);
  return next;
}

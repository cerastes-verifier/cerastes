// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/own_payload_dispose.c
// Pins: 0073 item 12 at a back edge (S59 (p): the dispose loop frees the entry but not its record; the back edge's token row alone): `entries_dispose` without `free(rec)`: the record's token is held at the end of an iteration and no instance covers it: one `leak` at the body's closing brace
// Pre-registered from record 0073 item 12 and S59 (p) (s59_p_record_not_freed_fail.vpr), one error at the body's closing brace (UNSURE: that no second row follows) . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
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
    free(e);
    e = next;
  }  // <- here
}

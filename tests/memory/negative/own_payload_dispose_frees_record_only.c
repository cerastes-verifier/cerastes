// expect: error leak @ L30
// mode: c23, c++20
// twin: tests/memory/own_payload_dispose.c
// Pins: 0073 item 12 (the node's own token and the payload's are two tokens): the loop frees the record but not the entry: the entry's block token and cells are held at the end of an iteration: one `leak` at the body's closing brace (the node's row, not the payload's)
// Pre-registered from record 0073 item 12, one error at the body's closing brace, before any run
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
    (void)e;
    e = next;
  }  // <- here
}

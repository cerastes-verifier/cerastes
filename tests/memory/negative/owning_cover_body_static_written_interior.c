// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_static_written.c
// Pins: the field receives the address of an int instead of an allocation: the hand-written clause is false at the return
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the return; on the frozen base verified (a wrong verdict: a file that only declares where could free x)
#include <cerastes.h>
#include <stdlib.h>

static int x;

struct buf {
  int *data;
  int n;
};

struct buf *where(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
    CERASTES_ENSURES(r, r->data == NULL || cerastes_owns_block(r->data))
{
  static struct buf s;
  s.data = &x;
  return &s;  // <- here
}

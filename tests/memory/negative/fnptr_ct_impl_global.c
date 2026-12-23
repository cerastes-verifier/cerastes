// expect: error function-type:permission @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 item 5: an implementer that writes a file-scope variable the type's contract does not name
#include <cerastes.h>
#include <stddef.h>

static int hits = 0;

typedef void event_fn(void)
    CERASTES_ENSURES(true);

void count_hit(void)
    CERASTES_REQUIRES(cerastes_owns(hits))
    CERASTES_ENSURES(cerastes_owns(hits))
{
  if (hits < 100) {
    hits = hits + 1;
  }
}

int use(void)
{
  event_fn *f = count_hit;  // <- here
  return f != NULL;
}

// expect: error permission @ L20
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_struct.c
// A const structure with static storage is never writable: a write through a pointer that was cast to the non-const type fails.
// tag::source[]
#include <cerastes.h>

struct config {
  int scale;
  int step[2];
};

static const struct config cfg = {3, {10, 20}};

int second(const struct config *c)
    CERASTES_REQUIRES(cerastes_reads(*c))
    CERASTES_ENSURES(r, cerastes_reads(*c) && r == c->step[1])
{
  struct config *m = (struct config *)c;
  m->scale = 4;                                 // <- the caller lent read access only
  return c->step[1];
}

int main(void)
{
  int w = second(&cfg);
  CERASTES_CHECK(w == 20);
  return w - 20;
}
// end::source[]

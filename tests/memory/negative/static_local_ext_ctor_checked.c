// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/static_local_ext_ctor.c
// Pins: record 0076 item 8: the declared-only `log_event` carries `s`'s atom, so the member is unknown after its call
#include <cerastes.h>
#include <stddef.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

void log_event(int k)
    CERASTES_ENSURES(true);

struct buf* buf_new(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  return NULL;
}

int stats(int k)
{
  static struct buf s;
  s.n = k;
  log_event(k);
  CERASTES_CHECK(s.n == k);  // <- here
  return s.n < 0;
}

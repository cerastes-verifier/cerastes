// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_ctor.c
// Pins: record 0076 item 8 (A) (M8): the constructor calls a declared-only function, so it carries `s`'s atom and by type hands `s` out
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
  log_event(0);
  return NULL;
}

int stats(int k)
{
  static struct buf s;  // <- here
  s.n = k;
  log_event(k);
  return s.n < 0;
}

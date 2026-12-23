// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a constructor of the structure's type that carries no atom of `s` does not hand it out: the `owning` `static` structure is accepted beside one declared-only call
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
  return s.n < 0;
}

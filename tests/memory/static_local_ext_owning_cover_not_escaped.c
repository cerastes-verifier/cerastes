// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the covered shape with an owner that is not escaped: the declared-only function takes no atom, so nothing is refused and the value is kept across it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

static struct buf* where(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;
  fire();
  return &s;
}

int main(void)
{
  struct buf* p = where();
  p->n = 1;
  fire();
  CERASTES_CHECK(p->n == 1);
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so a `reads` or `live` result of the type of its member is accepted beside it
#include <cerastes.h>
#include <stddef.h>

struct buf
{
  int n;
  int m;
};

struct outer
{
  struct buf in;
  int k;
};

const struct buf* get_read(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));

struct buf* get_live(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));

int use(int x)
{
  static struct outer s;
  const struct buf* a = get_read();
  struct buf* l = get_live();
  s.k = x;
  CERASTES_CHECK(s.k == x);
  return l == NULL || a->n < 0 || s.k < 0;
}

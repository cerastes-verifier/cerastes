// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so a `reads` or `live` result of the type of its member, an object reached through a member of a result and an object a returned structure holds are all accepted beside it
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

struct holder
{
  struct outer* b;
};

struct holder* get_held(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->b != NULL && cerastes_owns(*r->b));

struct pair
{
  int* p;
  int tag;
};

struct pair get_pair(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int use(int x)
{
  static struct outer s;
  const struct buf* a = get_read();
  struct buf* l = get_live();
  struct holder* h = get_held();
  struct pair c = get_pair();
  s.k = x;
  h->b->k = 1;
  *c.p = 1;
  CERASTES_CHECK(s.k == x);
  return l == NULL || a->n < 0 || s.k < 0;
}

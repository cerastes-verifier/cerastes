// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/static_local_ext_other_outputs_not_handed_out.c
// Pins: record 0076 item 8: the declared-only functions carry `s`'s atom, so the value set before their calls is unknown after them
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
  s.k = x;
  const struct buf* a = get_read();
  struct buf* l = get_live();
  CERASTES_CHECK(s.k == x);  // <- here
  return l == NULL || a->n < 0 || s.k < 0;
}

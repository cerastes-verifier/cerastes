// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_other_outputs_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): a `reads` output of the type of a member of the handed-out `s`: another unit may return `&where()->in`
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

const struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r))
{
  static struct outer s;  // <- here
  if (s.in.n < 100)
  {
    s.in.n = s.in.n + 1;
  }
  return &s;
}

int use(void)
{
  const struct buf* a = get_read();
  int v = a->n;
  const struct outer* q = where();
  CERASTES_CHECK(a->n == v);
  return v < q->k;
}

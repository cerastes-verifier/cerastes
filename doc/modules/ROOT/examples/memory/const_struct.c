// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const structure with static storage is read-only storage: a contract reads its members by name, and its address is lent to a function that reads it.
// Derived from tests/memory/const_stat_struct_scale.c and const_stat_struct_read.c.
// tag::source[]
#include <cerastes.h>

struct config {
  int scale;
  int step[2];
};

static const struct config cfg = {3, {10, 20}};

int scaled(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x * cfg.scale)     // a contract reads a member by name
{
  return x * cfg.scale;
}

int second(const struct config *c)
    CERASTES_REQUIRES(cerastes_reads(*c))
    CERASTES_ENSURES(r, cerastes_reads(*c) && r == c->step[1])
{
  return c->step[1];
}

int main(void)
{
  int v = scaled(4);
  int w = second(&cfg);                         // the object's address is lent for reading
  CERASTES_CHECK(v == 12 && w == 20);
  return (v - 12) + (w - 20);
}
// end::source[]

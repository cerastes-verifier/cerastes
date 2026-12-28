// expect: error check @ L54
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_body.c
// Pins: `check(false)` at the end of `main`: nothing inconsistent stands in the caller
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int total(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->id && p->id <= 100 && 0 <= p->count && p->count <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id + p->count)
{
  return p->id + p->count;
}

static int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && r == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct item a = {i, 1};
    if (a.id == 1) {
      i++;
      continue;
    }
    if (n == 9 && a.id == 2) {
      break;
    }
    if (a.id == 3) {
      return total(&a) - 1;
    }
    i++;
  }
  return r;
}

int main(void)
{
  int u = walk(5);
  int v = walk(9);
  CERASTES_CHECK((u == 0 || u == 3) && (v == 0 || v == 3));
  if (u != 3 || v != 0) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}

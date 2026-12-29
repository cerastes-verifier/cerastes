// expect: error precondition @ L27
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_forall.c
// Pins: a `cerastes_forall` over elements with a `const` member that does not hold at a call
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

CERASTES_PURE bool pos_id(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || p[i].id > 0;
}

static void need(const struct item *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(pos_id, p, n))
{
  (void)p;
}

int main(void)
{
  struct item a[2] = {{3, 0}, {-4, 0}};
  need(a, 2);  // <- here
  return 0;
}

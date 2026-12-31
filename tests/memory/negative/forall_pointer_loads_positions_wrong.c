// expect: error precondition @ L32
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8: the quantifier on the left of `||` with a count read from memory (`s->len`) is asked at the call: `a[1] <= b[1]` is false and `c > 0` too
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>

struct box {
  int len;
};

CERASTES_PURE bool below(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

void contracts(const int *a, const int *b, const struct box *s, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && cerastes_reads(*s) && s->len == 2 && (cerastes_forall(below, a, b, s->len) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && cerastes_reads(*s) && s->len == 2 && (cerastes_forall(below, a, b, s->len) || c > 0))
{
  (void)a;
  (void)b;
  (void)s;
  (void)c;
}

void caller(void)
{
  int a[2] = {1, 2};
  int b[2] = {3, 0};
  struct box s = {2};
  contracts(a, b, &s, 0);
  (void)a[0];
  (void)b[0];
}

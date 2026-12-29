// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1): counts that read memory in a requires: *n, a[0], a global scalar beside a global array, arithmetic over *n at the int boundary, a later obligation of the contract that rests on the quantified clause (`divided`), a fact over *n covering a smaller *m (`fewer`), and `bool`, enumeration and `char` members (C promotes each), with a caller; the program of the old pin forall_reject_argument_reads_memory.c under `1 <= n` (`first_at_least`)
// Pre-registered from record 0082 item 8 (A1), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

enum depth { ZERO, ONE, TWO };

struct counted {
  int items[4];
  bool one;
  enum depth depth;
  char used;
};

int length;
int data[4];

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool ge_m(int i, const int *a, int n, int m)
{
  return !(0 <= i && i < n) || a[i] >= m;
}

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

CERASTES_PURE bool first_if(int i, const int *a, bool one)
{
  return !(i == 0 && one) || a[i] >= 0;
}

CERASTES_PURE bool below_depth(int i, const int *a, enum depth d)
{
  return !(d == TWO && 0 <= i && i < 2) || a[i] >= 0;
}

CERASTES_PURE bool below_used(int i, const int *a, char n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int divided(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 1 <= *n && *n <= 4 && cerastes_forall(pos_at, a, *n))
    CERASTES_REQUIRES(100 / a[0] >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r == 1)
{
  (void)a;
  (void)n;
  return 1;
}

void fewer(const int *a, const int *n, const int *m)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && 0 <= *m && *m <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && cerastes_forall(nonneg, a, *m))
{
  (void)a;
  (void)n;
  (void)m;
}

int by_pointer(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 1 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r >= 0)
{
  (void)n;
  return a[0];
}

int below_top(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 2 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r >= 0)
{
  (void)n;
  return a[0];
}

void at_boundary(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && *n <= 2147483646 && cerastes_forall(keeps, a, 4, *n + 1))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

int first_at_least(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_m, a, n, a[0]))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  (void)n;
  return a[0];
}

void fill_data(void)
    CERASTES_REQUIRES(cerastes_owns(length) && cerastes_owns(data))
    CERASTES_ENSURES(cerastes_owns(length) && cerastes_owns(data) && length == 4 && cerastes_forall(nonneg, data, length))
{
  data[0] = 0;
  data[1] = 1;
  data[2] = 2;
  data[3] = 3;
  length = 4;
}

int by_kind(const struct counted *c)
    CERASTES_REQUIRES(cerastes_reads(*c) && c->one && c->depth == TWO && c->used == 2)
    CERASTES_REQUIRES(cerastes_forall(first_if, c->items, c->one))
    CERASTES_REQUIRES(cerastes_forall(below_depth, c->items, c->depth))
    CERASTES_REQUIRES(cerastes_forall(below_used, c->items, c->used))
    CERASTES_ENSURES(r, cerastes_reads(*c) && r >= 0)
{
  return c->items[1] + 0 * c->items[0];
}

int use(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {2, 5, 7};
  return first_at_least(a, 3);
}

int use_kind(void)
    CERASTES_ENSURES(r, r >= 0)
{
  struct counted c = {{1, 2, -3, -4}, true, TWO, 2};
  return by_kind(&c);
}

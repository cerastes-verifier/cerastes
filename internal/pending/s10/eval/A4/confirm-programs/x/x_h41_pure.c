#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int sum2(const int *p, int n)
    CERASTES_REQUIRES(n >= 2 && cerastes_reads_range(p, n))
{
  return p[0] > 100 || p[0] < -100 || p[1] > 100 || p[1] < -100 ? 0 : p[0] + p[1];
}
CERASTES_PURE long long total(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : total(p, n - 1) + p[n - 1];
}
// an alias writes what the function reads
void alias_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && sum2(p, 4) == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, 4))
{
  int *q = p + 1;
  *q = 50;
  CERASTES_CHECK(sum2(p, 4) == 1);
}
// the promise is made after a write
void promise_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && sum2(p, 4) == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, 4) && sum2(p, 4) == 1)
{
  p[0] = p[1];
}
void promise_ok(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && sum2(p, 4) == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, 4) && sum2(p, 4) == 1)
{
  p[0] = p[0];
}
// a recursive function over a range; a write at its last element
void total_bad(int *p, int n)
    CERASTES_REQUIRES(0 < n && n <= 1000 && cerastes_owns_range(p, n) && total(p, n) == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && total(p, n) == 0)
{
  p[n - 1] = 5;
}
// a write outside what it reads
void total_out_bad(int *p, int n)
    CERASTES_REQUIRES(1 < n && n <= 1000 && cerastes_owns_range(p, n) && total(p, n) == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 7;
  CERASTES_CHECK(total(p, n) == 0);
}
// the caller of a function that promises nothing
void fill(int *p, int n)
    CERASTES_REQUIRES(0 < n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  p[0] = 9;
}
void part_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && total(p, 4) == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 4))
{
  fill(p + 3, 1);
  CERASTES_CHECK(total(p, 4) == 0);
}
// a loop writes one element that the function reads
void loop_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4) && total(p, 4) == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 4))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    p[3] = i;
    i++;
  }
  CERASTES_CHECK(total(p, 4) == 0);
}
// the two states of one function
void old_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && sum2(p, 2) == 2)
{
  p[0] = 1;
  CERASTES_CHECK(p[0] == 1);
}
int main(void)
{
  return 0;
}

struct s10cell {
  int x;
};

CERASTES_PREDICATE bool s10cell(struct s10cell *c)
{
  return cerastes_owns_block(c);
}

void s10cell_touch(struct s10cell *c)
    CERASTES_REQUIRES(s10cell(c))
    CERASTES_ENSURES(s10cell(c))
{
  CERASTES_UNFOLD(s10cell(c));
  c->x = 1;
  CERASTES_FOLD(s10cell(c));
}

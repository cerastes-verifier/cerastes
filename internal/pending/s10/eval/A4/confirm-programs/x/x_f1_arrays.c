#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
CERASTES_PURE bool differs(int i, const int *a, int n, int x)
{
  return !(0 <= i && i < n) || a[i] != x;
}

// outside the range
void outside_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, 3))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(a[3] >= 0); // BAD
}
void outside_ok(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, 3))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(a[2] >= 0);
}
// a direct write, then the old fact
void write_bad(int *a, int n)
    CERASTES_REQUIRES(n > 1 && cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n)) // BAD
{
  a[1] = -1;
}
void write_ok(int *a, int n)
    CERASTES_REQUIRES(n > 1 && cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
{
  a[1] = 7;
}
// a write through an alias
void alias_bad(int *a, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  int *q = a + k;
  *q = -1;
  CERASTES_CHECK(a[2] >= 0); // BAD
}
void alias_ok(int *a, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  int *q = a + k;
  *q = -1;
  CERASTES_CHECK(k == 2 || a[2] >= 0);
}
// a callee writes
void scribble(int *a, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  (void)n;
  a[0] = -1;
}
void look(const int *a, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
}
void callee_bad(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  scribble(a, 4);
  CERASTES_CHECK(a[2] >= 0); // BAD
}
void callee_part_bad(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  scribble(a + 2, 2);
  CERASTES_CHECK(a[1] >= 0);
  CERASTES_CHECK(a[2] >= 0); // BAD
}
void callee_ok(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  look(a, 4);
  CERASTES_CHECK(a[2] >= 0);
}
// an empty range
void empty_bad(const int *a, int n)
    CERASTES_REQUIRES(n <= 0 && cerastes_reads_range(a, 1) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, 1))
{
  (void)n;
  CERASTES_CHECK(a[0] >= 0); // BAD
}
// the bound variable changes after the fact
void bound_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  int k = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, a, k));
  k = 4;
  CERASTES_CHECK(cerastes_forall(nonneg, a, k)); // BAD
}
// a second quantifier of the same function with another argument
void second_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(differs, a, 4, 5))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(cerastes_forall(differs, a, 4, 5));
  CERASTES_CHECK(cerastes_forall(differs, a, 4, 6)); // BAD
}
// the same function over another array
void other_bad(const int *a, const int *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads_range(b, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads_range(b, 4))
{
  CERASTES_CHECK(a[1] >= 0);
  CERASTES_CHECK(b[1] >= 0); // BAD
}
// with an offset
void offset_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a + 1, 3))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(a[3] >= 0);
  CERASTES_CHECK(a[0] >= 0); // BAD
}

int main(void)
{
  int a[4] = {0, 1, 2, -1};
  outside_ok(a);
  outside_bad(a);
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

#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

// a loop writes what the fact speaks of; the invariant does not say it
void loop_bad(int *a, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = -1;
    i = i + 1;
  }
  CERASTES_CHECK(a[2] >= 0); // BAD
}
void loop_ok(int *a, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, a, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 3;
    i = i + 1;
  }
  CERASTES_CHECK(a[2] >= 0);
}
// the fact holds up to i, and i is pushed on without a write
void skip_bad(int *a, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, a, i)) // BAD
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i != 1) {
      a[i] = 3;
    }
    i = i + 1;
  }
}
// break leaves with the fact for i only
void break_bad(int *a, int n, int stop)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(nonneg, a, n)) // BAD
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, a, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == stop) {
      break;
    }
    a[i] = 3;
    i = i + 1;
  }
}
// a write behind the front through an alias inside the loop
void behind_bad(int *a, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, a, i)) // BAD
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 3;
    a[0] = -4;
    i = i + 1;
  }
}
// found || forall: used where found is true
CERASTES_PURE bool differs(int i, const int *a, int n, int x)
{
  return !(0 <= i && i < n) || a[i] != x;
}
bool contains(const int *a, int n, int x)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r || cerastes_forall(differs, a, n, x)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(differs, a, i, x))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (a[i] == x) {
      return true;
    }
    i = i + 1;
  }
  return false;
}
void found_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  bool r = contains(a, 4, 9);
  if (r) {
    CERASTES_CHECK(a[1] != 9); // BAD
  } else {
    CERASTES_CHECK(a[1] != 9);
  }
}
// an iteration that writes a local array whose fact was proved before the loop
int local_bad(void)
    CERASTES_ENSURES(r, 0 <= r) // BAD
{
  int a[3] = {1, 2, 3};
  int i = 0;
  CERASTES_CHECK(cerastes_forall(nonneg, a, 3));
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = -i;
    i = i + 1;
  }
  return a[2];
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

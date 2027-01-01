#include <cerastes.h>
#include <stddef.h>

struct item {
  int used;
  int value;
};
CERASTES_PURE bool good(int i, const struct item *t, int n)
{
  return !(0 <= i && i < n) || !t[i].used || t[i].value >= 0;
}
CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
CERASTES_PURE bool same(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == cerastes_old(a[i]);
}
CERASTES_PURE bool sorted(int i, const int *a, int n)
{
  return !(0 <= i && i < n - 1) || a[i] <= a[i + 1];
}
// the quantified variable covers 0..255 only
CERASTES_PURE bool nonneg_uc(unsigned char i, const int *a, int n)
{
  return !(i < n) || a[i] >= 0;
}
int uc_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 300) && cerastes_forall(nonneg_uc, a, 300))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 300) && r >= 0) // BAD
{
  return a[299];
}
int uc_ok(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 300) && cerastes_forall(nonneg_uc, a, 300))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 300) && r >= 0)
{
  return a[255];
}
// a member switched on beside a value that the fact excused
void member_bad(struct item *t, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4))
    CERASTES_ENSURES(cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4)) // BAD
{
  struct item *q = &t[k];
  q->used = 1;
}
void member_ok(struct item *t, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4))
    CERASTES_ENSURES(cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4))
{
  struct item *q = &t[k];
  q->used = 0;
}
void member_int_alias_bad(struct item *t, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4))
    CERASTES_ENSURES(cerastes_owns_range(t, 4) && cerastes_forall(good, t, 4)) // BAD
{
  int *v = &t[k].value;
  *v = -3;
}
// "everything else is as it was"
void old_bad(int *a, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_forall(same, a, 4)) // BAD
{
  a[k] = 0;
}
void old_ok(int *a, int k)
    CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_owns_range(a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_forall(same, a, 4))
{
  int s = a[k];
  a[k] = 0;
  a[k] = s;
}
// a neighbour fact used backwards, and one element too far
void sorted_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(sorted, a, 3))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(a[1] <= a[2]);
  CERASTES_CHECK(a[2] <= a[3]); // BAD
}
void sorted_store_bad(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(sorted, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_forall(sorted, a, 4)) // BAD
{
  a[1] = a[1] + (a[1] < 1000);
}
// a global array written by a callee
int g[4];
void clobber(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[1] = -1;
}
void global_bad(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_owns(g))
{
  clobber();
  CERASTES_CHECK(g[1] >= 0); // BAD
}
void global_ok(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0] = 1;
  CERASTES_CHECK(g[1] >= 0);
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

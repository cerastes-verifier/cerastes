#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zeroed(size_t k, const int *p, size_t i)
{
  return !(k < i) || p[k] == 0;
}
// the invariant reads every element written so far: it holds a value
int filled_ok(size_t n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(zeroed, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
  int r = p[n - 1];
  free(p);
  return r;
}
// no fact about the value, only that there is one
CERASTES_PURE bool has_value(size_t k, const int *p, size_t i)
{
  return !(k < i) || p[k] >= INT_MIN;
}
int filled_any_ok(size_t n, int v)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(has_value, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = v;
    i++;
  }
  int r = p[n - 1];
  free(p);
  return r;
}
// the loop leaves one element out; the same invariant
int skipped_bad(size_t n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(has_value, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i != 1) {
      p[i] = 0;
    }
    i++;
  }
  int r = p[1];
  free(p);
  return r;
}
// reads behind what the invariant says
int ahead_bad(size_t n, size_t stop)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(has_value, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == stop) {
      break;
    }
    p[i] = 0;
    i++;
  }
  int r = p[n - 1];
  free(p);
  return r;
}
int main(void)
{
  return filled_ok(4) + filled_any_ok(4, 0);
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

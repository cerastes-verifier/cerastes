// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_annotation @ L48
// expect: rejected cerastes-unsupported_annotation @ L56
// expect: rejected cerastes-unsupported_annotation @ L65
// expect: rejected cerastes-unsupported_annotation @ L74
// mode: c23, c++20
// twin: tests/memory/forall_offset_local.c
// Pins: record 0086 item 8, question 2243 (c): the other ways to write pointer arithmetic as a quantifier's argument in a position that item 8 opened: `1 + a`, a local pointer's `q + 1`, a global array's `g + 1` in `main`, an array parameter's `v + 1`, an offset of zero `&a[0]`, and the second of two bases.  Every program is right
// Pre-registered from record 0086 items 6 to 8 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>

static int g[3] = {1, 2, 3};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool le2(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

void offset_first(int c)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, 1 + a, 2));  // <- here
  (void)a[0];
  (void)c;
}

void local_pointer(int c)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, q + 1, 2));  // <- here
  (void)a[0];
  (void)q;
  (void)c;
}

void array_parameter(const int v[], int c)
    CERASTES_REQUIRES(cerastes_reads_range(v, 3) && (c > 0 || cerastes_forall(nonneg, v, 3)))
    CERASTES_ENSURES(cerastes_reads_range(v, 3))
{
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, v + 1, 2));  // <- here
  (void)v;
  (void)c;
}

void offset_of_nothing(int c)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, &a[0], 2));  // <- here
  (void)a[0];
  (void)c;
}

void second_base(int c)
{
  int a[3] = {1, 2, 3};
  int b[3] = {2, 3, 4};
  CERASTES_CHECK(c > 0 || cerastes_forall(le2, a, b + 1, 2));  // <- here
  (void)a[0];
  (void)b[0];
  (void)c;
}

int main(void)
{
  int c = 0;
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, g + 1, 2));  // <- here
  (void)g[0];
  return c;
}

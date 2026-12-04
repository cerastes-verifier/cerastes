// audit C-c A.2: a quantifier at an offset in a check: values, the flag row, the bound row, the permission rows. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
int v_ok(void) { int a[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); return a[0]; }
int v_ok2(void) { int a[4] = {-1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3)); return a[0]; }
int v_last(void) { int a[4] = {1, 2, 3, -4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); /*W*/
  return a[0]; }
int v_first(void) { int a[4] = {1, -2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); /*W*/
  return a[0]; }
int v_short(void) { int a[4] = {1, 2, 3, -4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 2)); return a[0]; }
int f_ok(void) { int a[4]; a[1] = 1; a[2] = 2; a[3] = 3; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); return a[1]; }
int f_last(void) { int a[4]; a[0] = 0; a[1] = 1; a[2] = 2; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); /*W*/
  return a[1]; }
int f_first(void) { int a[4]; a[0] = 0; a[2] = 2; a[3] = 3; CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3)); /*W*/
  return a[0]; }
int b_past(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 2, 3)); /*W*/
  return a[0]; }
int b_arg(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 5, 0)); /*W*/
  return a[0]; }
int b_end(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 4, 0)); return a[0]; }
int b_end1(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(cerastes_forall(nonneg, a + 4, 1)); /*W*/
  return a[0]; }
int p_ok(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 2)); return 0; }
int p_below(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(cerastes_forall(nonneg, p, 2)); /*W*/
  return 0; }
int p_past(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(cerastes_forall(nonneg, p + 2, 2)); /*W*/
  return 0; }
int p_val(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == -6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 2)); /*W*/
  return 0; }
int p_null(int *p) { CERASTES_CHECK(cerastes_forall(nonneg, p + 1, 0)); /*W*/
  return 0; }
int t_ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2)); return a[0]; }
int t_w1(void) { int a[4] = {0, 1, 3, 2}; CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2)); /*W*/
  return a[0]; }
int t_w2(void) { int a[4] = {0, 2, 1, 3}; CERASTES_CHECK(cerastes_forall(le2, a + 1, a + 2, 2)); /*W*/
  return a[0]; }
int t_rev(void) { int a[4] = {5, 6, 3, 4}; CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 2)); return a[0]; }
int t_revw(void) { int a[4] = {5, 6, 3, 7}; CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 2)); /*W*/
  return a[0]; }
int t_past(void) { int a[4] = {5, 6, 3, 7}; CERASTES_CHECK(cerastes_forall(le2, a + 2, a, 3)); /*W*/
  return a[0]; }

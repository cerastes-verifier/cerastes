// audit C-c A.3: a pure application at an offset in a check: named array and parameter, one-off twins. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
int n_ok(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(a + 1, 3) == 2); CERASTES_CHECK(lastof(a + 1, 3) == 4); CERASTES_CHECK(first(&a[3], 1) == 4); return a[0]; }
int n_v1(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(a + 1, 3) == 1); /*W*/
  return a[0]; }
int n_v2(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(lastof(&a[1], 2) == 4); /*W*/
  return a[0]; }
int n_past(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(lastof(a + 1, 4) == 4 || a[0] == 1); /*W*/
  return a[0]; }
int n_past2(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(a + 4, 1) == 4 || a[0] == 1); /*W*/
  return a[0]; }
int n_arg(void) { int a[4] = {1, 2, 3, 4}; CERASTES_CHECK(first(a + 5, 1) == 4 || a[0] == 1); /*W*/
  return a[0]; }
int n_u_ok(void) { int a[4]; a[1] = 2; a[2] = 3; a[3] = 4; CERASTES_CHECK(lastof(a + 1, 3) == 4); return a[1]; }
int n_u_w(void) { int a[4]; a[0] = 1; a[1] = 2; a[2] = 3; CERASTES_CHECK(lastof(a + 1, 3) == 4 || a[0] == 1); /*W*/
  return a[1]; }
int p_ok(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(first(p + 1, 2) == 5); CERASTES_CHECK(lastof(p + 1, 2) == 6); CERASTES_CHECK(first(p + 2, 1) == 6); return 0; }
int p_val(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(first(p + 2, 1) == 5); /*W*/
  return 0; }
int p_below(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6 && n == 1) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(first(p, 2) == 7 || n >= 1); /*W*/
  return 0; }
int p_past(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6 && n == 1) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{ CERASTES_CHECK(first(p + 2, 2) == 7 || n >= 1); /*W*/
  return 0; }
int p_null(int *p, int n) CERASTES_REQUIRES(n == 1)
{ CERASTES_CHECK(first(p + 1, 1) == 7 || n >= 1); /*W*/
  return 0; }
int p_local(void) { int a[4] = {1, 2, 3, 4}; int *q = a + 1; CERASTES_CHECK(first(q + 1, 2) == 3); CERASTES_CHECK(lastof(q + 1, 2) == 4); return a[0]; }
int p_local_w(void) { int a[4] = {1, 2, 3, 4}; int *q = a + 1; CERASTES_CHECK(lastof(q + 1, 3) == 4 || a[0] == 1); /*W*/
  return a[0]; }

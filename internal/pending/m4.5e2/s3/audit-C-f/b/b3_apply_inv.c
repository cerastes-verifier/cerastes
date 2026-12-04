// audit C-c A.3: a pure application at an offset in a loop invariant: the interval frame, the flags, preservation. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
int n_ok(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 2 && lastof(a + 1, 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int n_w0_ok(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 2 && lastof(a + 1, 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { a[0] = 7; i++; }
  return a[0]; }
int n_w1(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 2) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { a[1] = 7; i++; }
  return a[0]; }
int n_w3(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && lastof(a + 1, 3) == 4) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { a[3] = 7; i++; }
  return a[0]; }
int n_entry(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && first(a + 1, 3) == 1) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int n_past(void) { int a[4] = {1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (lastof(a + 1, 4) == 4 || i >= 0)) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int n_uninit(void) { int a[4]; int i = 0; a[0] = 1; a[1] = 2; a[2] = 3;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (lastof(a + 1, 3) == 4 || i >= 0)) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int n_uninit_ok(void) { int a[4]; int i = 0; a[1] = 2; a[2] = 3; a[3] = 4;
  CERASTES_INVARIANT(0 <= i && i <= 3 && lastof(a + 1, 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[1]; }
int p_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n) == 3 && (lastof(p + 2, n - 1) == 7 || i >= 0)) CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
int p_below(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (first(p, n) == 3 || i >= 0)) /*W*/
  CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
int p_past(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (first(p + 2, n) == 3 || i >= 0)) /*W*/
  CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
int p_write(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n - 1) == 3) /*W*/
  CERASTES_DECREASES(n - i) while (i < n) { p[1] = 4; i++; }
  return 0; }
int p_write0_ok(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n - 1) == 3) CERASTES_DECREASES(n - i) while (i < n) { p[0] = 4; i++; }
  return 0; }

#include <cerastes.h>
#include <stdlib.h>
struct S { int a; int n; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int sink(int x) { return x == 0 ? 1 : 2; }
int u_if(void) { int a[3]; int i = 0;
  LOOP while (i < 3) { if (i != 1) { a[i] = 7; } i = i + 1; }
  return sink(a[1]); }
int u_continue(void) { int a[3]; int i;
  LOOP for (i = 0; i < 3; i++) { if (i == 1) { continue; } a[i] = 7; }
  return sink(a[1]); }
int u_break(void) { int a[3]; int i = 0;
  LOOP while (i < 3) { if (i == 1) { break; } a[i] = 7; i = i + 1; }
  return sink(a[1]); }
int u_cell(void) { int x; int *p = &x; int i = 0;
  LOOP while (i < 3) { if (i == 5) { *p = 7; } i = i + 1; }
  return sink(x); }
int u_scalar(int n) { int x; int i = 0;
  LOOP while (i < 3) { i == n ? (x = 7) : 0; i = i + 1; }
  return sink(x); }
int u_member(void) { struct S s; int i = 0;
  LOOP while (i < 3) { s.a = 7; i = i + 1; }
  return sink(s.n); }
int u_zero_iter(int n) CERASTES_REQUIRES(0 <= n && n <= 3) { int x; int *p = &x; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { *p = 7; i = i + 1; }
  return sink(x); }
int u_heap(unsigned n) CERASTES_REQUIRES(n == 3u) { int *h = (int *)malloc(n * sizeof(int)); int i = 0; int r; if (h == NULL) { return 0; }
  LOOP while (i < 3) { if (i != 1) { h[i] = 7; } i = i + 1; }
  r = sink(h[1]); free(h); return r; }
int u_nested(void) { int a[3]; int i = 0; int j = 0;
  LOOP while (i < 3) { j = 1;
    CERASTES_INVARIANT(1 <= j && j <= 3) CERASTES_DECREASES(3 - j)
    while (j < 3) { a[j] = 7; j = j + 1; }
    i = i + 1; }
  return sink(a[0]); }
int u_copy_uninit(void) { struct S s; struct S t; int i = 0; s.a = 1;
  LOOP while (i < 3) { t = s; i = i + 1; }
  return sink(t.n); }
int main(void) { return u_if() + u_continue() * 0 > 9; }

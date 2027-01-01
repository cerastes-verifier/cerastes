#include <cerastes.h>
struct S { int a; int n; };
#define LI CERASTES_INVARIANT(0 <= i && i <= 2) CERASTES_DECREASES(2 - i)
#define LJ CERASTES_INVARIANT(0 <= j && j <= 2) CERASTES_DECREASES(2 - j)
int n_outer_write(void) { int x = 5; int *p = &x; int i = 0; int j = 0;
  LI while (i < 2) { j = 0;
    LJ while (j < 2) { j = j + 1; }
    CERASTES_CHECK(x == 5);
    *p = 9; i = i + 1; }
  return 0; }
int n_outer_write_scalar(void) { int x = 5; int i = 0; int j = 0;
  LI while (i < 2) { j = 0;
    LJ while (j < 2) { j = j + 1; }
    CERASTES_CHECK(x == 5);
    x = 9; i = i + 1; }
  return 0; }
int n_inner_write(void) { int x = 5; int *p = &x; int i = 0; int j = 0;
  LI while (i < 2) { j = 0;
    LJ while (j < 2) { j == 1 ? (*p = 9) : 0; j = j + 1; }
    i = i + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int n_cell_in_init(void) { int x = 5; int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2) CERASTES_DECREASES(2 - k)
  while (k < 2) { int i = 0;
    CERASTES_DECREASES(2 - i) CERASTES_INVARIANT(0 <= i && i <= 2)
    for (int *q = &i; i < 2;) { x = i; ++*q; }
    k = k + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int n_do_once(void) { int x = 5; int *p = &x; int i = 0;
  LI while (i < 2) { do { if (i == 1) { *p = 9; break; } } while (0); i = i + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int n_two_loops(void) { int x = 5; int *p = &x; int i = 0; int j = 0;
  LI while (i < 2) { *p = 9; i = i + 1; }
  LJ while (j < 2) { j = j + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int n_goto_out(void) { int x = 5; int *p = &x; int i = 0;
  LI while (i < 2) { if (i == 1) { *p = 9; goto out; } i = i + 1; }
  return 0;
out:
  CERASTES_CHECK(x == 5); return 0; }
int n_break_out(void) { int x = 5; int *p = &x; int i = 0;
  CERASTES_INVARIANT(x == 5) LI while (i < 2) { if (i == 1) { *p = 9; break; } i = i + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int n_body_cell(void) { int y = 0; int i = 0;
  LI while (i < 2) { int c; int *pc = &c; if (i == 0) { *pc = 7; } y = *pc * 0; i = i + 1; }
  return y; }
int n_struct_const(void) { struct S s = {1, 5}; struct S t = {2, 9}; struct S *p = s.a == 1 ? &s : &t; int i = 0;
  LI while (i < 2) { *p = t; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return 0; }
int main(void) { return 0; }

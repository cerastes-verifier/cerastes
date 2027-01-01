#include <cerastes.h>
// every function: x is 5 before the loop and is written in it; the check after the loop is false in the run
struct S { int a; int n; };
int f_cond(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { i == 1 ? (x = 9) : 0; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_comma(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { i = (x = 9, i + 1); }
  CERASTES_CHECK(x == 5); return x; }
int f_and(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { if (i == 1 && (x = 9) != 0) { ; } i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_while_cond(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3 && (x = 9) != 0) { i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_step(void) { int x = 5; int i;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i++, x = 9) { ; }
  CERASTES_CHECK(x == 5); return x; }
int f_compound(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { x ^= 4; i += 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_decl_init(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { int t = (x = 9); i = i + 1; (void)t; }
  CERASTES_CHECK(x == 5); return x; }
int f_init_list(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { struct S t = {(x = 9), 2}; i = i + 1; x = x + t.n * 0; }
  CERASTES_CHECK(x == 5); return x; }
int f_switch(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { switch (x = i) { case 1: break; default: break; } i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int id(int v) CERASTES_REQUIRES(v >= 0) { return v; }
int f_arg(void) { int x = 5; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { (void)id(x = 9); i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_struct_member(void) { struct S s = {1, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { s.n = 9; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int f_struct_copy(void) { struct S s = {1, 5}; struct S t = {2, 9}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { s = t; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int f_struct_lit(void) { struct S s = {1, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { s = (struct S){2, 9}; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int main(void) { return 0; }

#include <cerastes.h>
struct S { int a; int n; };
struct A { int v[3]; int n; };
struct H { int *p; int k; };
struct HH { struct H h; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int f_cond(void) { int x = 5; int *p = &x; int i = 0;
  LOOP while (i < 3) { i == 1 ? (*p = 9) : 0; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_comma(void) { int x = 5; int *p = &x; int i = 0;
  LOOP while (i < 3) { i = (*p = 9, i + 1); }
  CERASTES_CHECK(x == 5); return x; }
int f_second_name(void) { int x = 5; int *p = &x; int *q = p; int i = 0;
  LOOP while (i < 3) { *q = 9; i = i + 1; }
  CERASTES_CHECK(*p == 5); return x; }
int f_incr(void) { int x = 5; int *p = &x; int i = 0;
  LOOP while (i < 3) { *p ^= 4; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_struct_copy(void) { struct S s = {1, 5}; struct S t = {2, 9}; struct S *ps = &s; struct S *pt = &t; int i = 0;
  LOOP while (i < 3) { *ps = *pt; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int f_struct_arr_copy(void) { struct A s = {{1, 2, 3}, 5}; struct A t = {{4, 5, 6}, 9}; struct A *ps = &s; int i = 0;
  LOOP while (i < 3) { *ps = t; i = i + 1; }
  CERASTES_CHECK(s.v[1] == 2); return s.n; }
int f_struct_lit(void) { struct S s = {1, 5}; struct S *ps = &s; int i = 0;
  LOOP while (i < 3) { *ps = (struct S){2, 9}; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int f_member_addr(void) { struct S s = {1, 5}; int *pm = &s.n; int i = 0;
  LOOP while (i < 3) { *pm = 9; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return s.n; }
int f_ptr_in_struct(void) { int x = 5; struct H h = {&x, 0}; int i = 0;
  LOOP while (i < 3) { *h.p = 9; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_ptr_in_struct2(void) { int x = 5; struct HH h = {{&x, 0}}; struct HH *ph = &h; int i = 0;
  LOOP while (i < 3) { *ph->h.p = 9; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_ptr_ptr(void) { int x = 5; int y = 7; int *p = &x; int **pp = &p; int i = 0;
  LOOP while (i < 3) { *pp = &y; i = i + 1; }
  CERASTES_CHECK(*p == 5); return x; }
int f_ptr_ptr2(void) { int x = 5; int *p = &x; int **pp = &p; int i = 0;
  LOOP while (i < 3) { **pp = 9; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int f_lit_addr(void) { int *p = &(int){5}; int i = 0;
  LOOP while (i < 3) { *p = 9; i = i + 1; }
  CERASTES_CHECK(*p == 5); return *p; }
int f_arr_ptr_step(void) { int a[4] = {5, 5, 5, 5}; int *p = a; int i = 0;
  CERASTES_INVARIANT(p == a + i) LOOP while (i < 3) { *p++ = 9; i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return a[1]; }
int f_elem_ptr(void) { int a[4] = {5, 5, 5, 5}; int *p = &a[1]; int i = 0;
  LOOP while (i < 3) { *p = 9; i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return a[1]; }
int f_index_side(void) { int a[4] = {5, 5, 5, 5}; int x = 5; int i = 0;
  LOOP while (i < 3) { a[x = 1] = 9; i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return x; }
int f_index_side2(void) { int a[4] = {5, 5, 5, 5}; int x = 5; int i = 0;
  LOOP while (i < 3) { a[x = 1] = 9; i = i + 1; }
  CERASTES_CHECK(x == 5); return x; }
int main(void) { return f_cond() + f_comma() + f_second_name() + f_incr() + f_struct_copy() + f_struct_arr_copy() + f_struct_lit() + f_member_addr() + f_ptr_in_struct() + f_ptr_in_struct2() + f_ptr_ptr() + f_ptr_ptr2() + f_lit_addr() + f_arr_ptr_step() + f_elem_ptr() + f_index_side() + f_index_side2() > 0 ? 0 : 1; }

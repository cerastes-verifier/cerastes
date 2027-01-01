#include <cerastes.h>
#include <string.h>
#include <stdbool.h>
struct S { int a; int n; };
struct N { struct S s; struct S t; int z; };
struct L { struct L *next; int v; };
struct AR { int v[3]; int n; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int *pick(int *p, int *q) CERASTES_ENSURES(r, r == p) { (void)q; return p; }
int g_memset(void) { char a[4] = {5, 5, 5, 5}; int i = 0;
  LOOP while (i < 3) { memset(a, 9, sizeof a); i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return 0; }
int g_memcpy(void) { char a[4] = {5, 5, 5, 5}; char b[4] = {9, 9, 9, 9}; int i = 0;
  LOOP while (i < 3) { memcpy(a, b, 2); i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return 0; }
int g_memcpy_off(void) { char a[4] = {5, 5, 5, 5}; char b[4] = {9, 9, 9, 9}; int i = 0;
  LOOP while (i < 3) { memcpy(a + 1, b, 2); i = i + 1; }
  CERASTES_CHECK(a[1] == 5); return 0; }
int g_strcpy(void) { char a[4] = "ab"; int i = 0;
  LOOP while (i < 3) { strcpy(a, "xy"); i = i + 1; }
  CERASTES_CHECK(a[1] == 'b'); return 0; }
int g_chain(void) { int x = 5; int y = 5; int *p = &x; int *q = &y; int i = 0;
  LOOP while (i < 3) { *p = *q = 9; i = i + 1; }
  CERASTES_CHECK(y == 5); return 0; }
int g_chain2(void) { int x = 5; int y = 5; int *q = &y; int i = 0;
  LOOP while (i < 3) { x = (*q = 9); i = i + 1; }
  CERASTES_CHECK(y == 5); return x * 0; }
int g_nested_path(void) { struct N n = {{1, 2}, {3, 5}, 0}; struct S *p = &n.t; int i = 0;
  LOOP while (i < 3) { n.s.n = 1; p->n = 9; i = i + 1; }
  CERASTES_CHECK(n.t.n == 5); return 0; }
int g_nested_copy(void) { struct N n = {{1, 2}, {3, 5}, 0}; int i = 0;
  LOOP while (i < 3) { n.t = n.s; i = i + 1; }
  CERASTES_CHECK(n.t.n == 5); return 0; }
int g_whole_over_member(void) { struct N n = {{1, 2}, {3, 5}, 0}; struct N m = {{9, 9}, {9, 9}, 9}; int *p = &n.t.n; int i = 0;
  LOOP while (i < 3) { n = m; i = i + 1; }
  CERASTES_CHECK(*p == 5); return 0; }
int g_list(void) { struct L b = {NULL, 5}; struct L a = {&b, 1}; struct L *p = &a; int i = 0;
  LOOP while (i < 3) { p->next->v = 9; i = i + 1; }
  CERASTES_CHECK(b.v == 5); return 0; }
int g_member_incr(void) { struct S s = {1, 5}; struct S *p = &s; int i = 0;
  LOOP while (i < 3) { p->n ^= 4; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return 0; }
int g_amp_member(void) { struct S s = {1, 5}; int i = 0;
  LOOP while (i < 3) { (&s)->n = 9; i = i + 1; }
  CERASTES_CHECK(s.n == 5); return 0; }
int g_index0(void) { int x = 5; int i = 0;
  LOOP while (i < 3) { (&x)[0] = 9; i = i + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int g_member_arr(void) { struct AR s = {{5, 5, 5}, 0}; int *p = s.v; int i = 0;
  LOOP while (i < 3) { p[1] = 9; s.n = 1; i = i + 1; }
  CERASTES_CHECK(s.v[1] == 5); return 0; }
int g_member_arr_idx(void) { struct AR s = {{5, 5, 5}, 0}; int i = 0;
  LOOP while (i < 3) { s.v[i] = 9; i = i + 1; }
  CERASTES_CHECK(s.v[1] == 5); return 0; }
int g_retarget(void) { int x = 5; int y = 5; int *p = &x; int i = 0;
  CERASTES_INVARIANT(p == &x || p == &y) LOOP while (i < 3) { *(p = &y) = 9; i = i + 1; }
  CERASTES_CHECK(y == 5); return 0; }
int g_retarget2(void) { int x = 5; int y = 7; int *p = &x; int i = 0;
  CERASTES_INVARIANT(p == &x || p == &y) LOOP while (i < 3) { p = &y; i = i + 1; }
  CERASTES_CHECK(*p == 5); return 0; }
int g_bool(void) { bool b = 1; bool *p = &b; int i = 0;
  LOOP while (i < 3) { *p = 0; i = i + 1; }
  CERASTES_CHECK(b); return 0; }
int g_two_params(int *p, int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && *p == 5) { int i = 0; int x = 5; int *r = &x;
  LOOP while (i < 3) { *r = *q; i = i + 1; }
  CERASTES_CHECK(x == 5); return 0; }
int main(void) { return 0; }

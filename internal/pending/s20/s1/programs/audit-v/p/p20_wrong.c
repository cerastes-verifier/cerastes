#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
struct T { struct P a[2]; struct P b; int k; };
struct H { int *p; };
struct M { int n; int m[2][2]; };
struct N { struct N *next; int x; int y; };
struct S g;
struct S g2;
void set(struct H h)
    CERASTES_REQUIRES(cerastes_owns(*h.p))
    CERASTES_ENSURES(cerastes_owns(*h.p))
{ *h.p = 9; }
void two(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{ *p = 9; *q = 8; }
void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{ a[0] = 9; }
int wa(void)
{
  struct T s = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  struct P *q = &s.a[1];
  int i = 0;
  LOOP3(i) { q->x = i; i = i + 1; }
  CERASTES_CHECK(s.a[1].x == 7); /* W: line 26 */
  return 0;
}
int wb(void)
{
  struct P s = {1, 2};
  struct H h;
  h.p = &s.x;
  int i = 0;
  LOOP3(i) { set(h); i = i + 1; }
  CERASTES_CHECK(s.x == 1); /* W: line 36 */
  return 0;
}
int wc(void)
{
  struct P u = {5, 6};
  int x = 4;
  int i = 0;
  LOOP3(i) { two(&u.x, &x); i = i + 1; }
  CERASTES_CHECK(x == 4); /* W: line 45 */
  return 0;
}
int wd(void)
{
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  do { s.n = i; i = i + 1; } while (i < 3);
  CERASTES_CHECK(s.n == 5); /* W: line 55 */
  return 0;
}
void we(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->n == 5)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  if (p == &g) {
    int i = 0;
    LOOP3(i) { g.n = 9; i = i + 1; }
    CERASTES_CHECK(p->n == 5); /* W: line 65 */
  }
}
int wf(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{4, 5, 6}, 7};
  int i = 0;
  LOOP3(i) { s = t; i = i + 1; }
  CERASTES_CHECK(s.n == 5); /* W: line 74 */
  return 0;
}
int wg(void)
{
  struct M t = {9, {{5, 6}, {7, 8}}};
  int i = 0;
  LOOP3(i) { t.m[1][1] = i; t.n = i; i = i + 1; }
  CERASTES_CHECK(t.m[1][1] == 8); /* W: line 82 */
  return 0;
}
void wh(struct N *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*p->next) && p->next->y == 5)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*p->next))
{
  int i = 0;
  LOOP3(i) { p->next->y = 9; p->x = i; i = i + 1; }
  CERASTES_CHECK(p->next->y == 5); /* W: line 91 */
}
int wi(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) {
    int j = 0;
    LOOP3(j) { t.n = 9; j = j + 1; }
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(t.n == 5); /* W: line 104 */
  return 0;
}
int wk(void)
{
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) { z(s.a); s.n = i; i = i + 1; }
  CERASTES_CHECK(s.a[0] == 1); /* W: line 112 */
  return 0;
}
void wl(int *r)
    CERASTES_REQUIRES(cerastes_owns(*r) && *r == 5)
    CERASTES_ENSURES(cerastes_owns(*r))
{
  if (r == &g2.n) {
    int i = 0;
    LOOP3(i) { g2.n = 9; g.n = 1 * 0 + g2.n * 0; i = i + 1; }
    CERASTES_CHECK(*r == 5); /* W: line 122 */
  }
}
void wm(int *r)
    CERASTES_REQUIRES(cerastes_owns(*r) && *r == 5)
    CERASTES_ENSURES(cerastes_owns(*r))
{
  if (r == &g2.n) {
    int i = 0;
    LOOP3(i) { *r = 9; i = i + 1; }
    CERASTES_CHECK(g2.n == 5); /* W: line 133 */
  }
}
int wn(void)
{
  struct T s = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  struct T t = {{{1, 2}, {7, 4}}, {5, 6}, 9};
  struct T *z = &t;
  int i = 0;
  LOOP3(i) { z->b.y = 9; s.k = i; i = i + 1; }
  CERASTES_CHECK(t.b.y == 6); /* W: line 143 */
  return 0;
}
int main(void) { return 0; }

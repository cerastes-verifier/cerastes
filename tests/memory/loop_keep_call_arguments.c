// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 5, rule C: a callee reached through the address of a member of a named local writes only below it: z(s.a) keeps s.b, z(c) keeps d, w(&t) keeps s, sx(&v[i].x) keeps v[1].y
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[3];
  int b[3];
};

struct P {
  int x;
  int y;
};

void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[0] = 9;
}

void w(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->a[2] = 7;
}

void sx(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

int member_and_array(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z(s.a);
    i = i + 1;
  }
  CERASTES_CHECK(s.b[1] == 5);
  return s.a[0] * 0 + s.b[1] * 0;
}

int array(void)
{
  int c[3] = {1, 2, 3};
  int d[3] = {4, 5, 6};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z(c);
    i = i + 1;
  }
  CERASTES_CHECK(d[1] == 5);
  return c[0] * 0 + d[1] * 0;
}

int whole_struct(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  struct S t = {{1, 2, 3}, {4, 5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    w(&t);
    i = i + 1;
  }
  CERASTES_CHECK(s.b[1] == 5);
  return s.b[1] * 0 + t.a[0] * 0;
}

int element_member(void)
{
  struct P v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    sx(&v[i].x);
    i = i + 1;
  }
  CERASTES_CHECK(v[1].y == 4);
  return v[1].y * 0;
}

int main(void)
{
  int r = member_and_array() * 0;
  r = r + array() * 0;
  r = r + whole_struct() * 0;
  r = r + element_member() * 0;
  return r;
}

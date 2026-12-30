#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
int f_do(void)
{
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  do { s.n = i; i = i + 1; } while (i < 3);
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0;
}
int f_for(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{1, 2, 3}, 5};
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i = i + 1) {
    if (i == 1) { continue; }
    t.a[i] = 7;
    if (i == 2) { break; }
  }
  CERASTES_CHECK(s.a[2] == 3);
  CERASTES_CHECK(t.n == 5);
  return s.n * 0 + t.n * 0;
}
int f_goto(void)
{
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) { s.n = i; if (i == 1) { goto out; } i = i + 1; }
out:
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0;
}
int f_ret(void)
{
  struct S s = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) { s.n = i; if (i == 1) { return s.a[2] - 3; } i = i + 1; }
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0;
}
int f_nest(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{1, 2, 3}, 5};
  int i = 0;
  LOOP3(i) {
    int j = 0;
    LOOP3(j) { t.n = j; j = j + 1; }
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
  CERASTES_CHECK(t.a[1] == 2);
  return s.n * 0 + t.n * 0;
}
int main(void) { return f_do() + f_for() + f_goto() + f_ret() + f_nest(); }

#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
int f(void)
{
  static struct S s = {{1, 2, 3}, 5};
  static struct S t = {{1, 2, 3}, 5};
  struct S u = {{7, 8, 9}, 1};
  int i = 0;
  LOOP3(i) { s.n = i; t.a[1] = i; u.a[0] = i; i = i + 1; }
  CERASTES_CHECK(u.n == 1);
  return 0;
}
int main(void) { return f(); }

#include <cerastes.h>
#include <stddef.h>
struct S { int a[3]; int n; };
int f(void)
{
  static struct S s;
  static struct S t;
  s.a[1] = 5;
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      t.a[1] = i;
      i = i + 1;
    }
  }
  CERASTES_CHECK(s.a[1] == 5);
  return 0;
}
int main(void) { return f(); }

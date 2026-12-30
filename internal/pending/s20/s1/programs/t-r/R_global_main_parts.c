#include <cerastes.h>
#include <stddef.h>
struct S { int a[3]; int n; };
struct S gs;
int main(void)
{
  gs.a[1] = 5;
  {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.n = i;
      i = i + 1;
    }
  }
  CERASTES_CHECK(gs.a[1] == 5);
  return 0;
}

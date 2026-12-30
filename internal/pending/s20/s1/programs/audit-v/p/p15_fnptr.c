#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
typedef void (*setter)(int *);
void sx(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{ *p = 9; }
int f(void)
{
  struct P s = {1, 2};
  struct P u = {5, 6};
  setter fp = sx;
  int i = 0;
  LOOP3(i) { fp(&u.x); i = i + 1; }
  CERASTES_CHECK(s.y == 2 && s.x == 1);
  CERASTES_CHECK(u.y == 6);
  return 0;
}
int main(void) { return f(); }

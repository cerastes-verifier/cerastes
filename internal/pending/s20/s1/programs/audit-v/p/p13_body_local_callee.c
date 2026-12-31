#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
void sx(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{ *p = 9; }
int *id(int *p)
    CERASTES_ENSURES(r, r == p)
{ return p; }
int f(void)
{
  struct P s = {1, 2};
  struct P u = {5, 6};
  int i = 0;
  LOOP3(i) {
    struct P t = {i, i};
    sx(&t.x);
    sx(id(&u.x));
    i = i + 1 + t.x * 0;
  }
  CERASTES_CHECK(s.y == 2 && s.x == 1);
  CERASTES_CHECK(u.y == 6);
  return 0;
}
int main(void) { return f(); }

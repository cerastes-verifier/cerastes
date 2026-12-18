// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two functions that name the same literal, called one after the other and in one expression: each call gives its share back, so the caller keeps its own (the shares sum to at most write / (L + 1) at every point)
// Pre-registered from record 0075 item 9 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int a(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int b(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int sum(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 97)
{
  int x = a();
  int y = b() + a();
  return x + y;
}

int main(void)
{
  int s = sum();
  CERASTES_CHECK(s == 292);
  (void)s;
  return 0;
}

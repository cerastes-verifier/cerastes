// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_static_local.c
// Pins: the two blocks are distinct: g's T is {10, 20, 30}, so g(i) in [1, 3] fails the postcondition at g's return
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {1, 2, 3};
  return T[i];
}

int g(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {10, 20, 30};
  return T[i];  // <- here
}

int main(void)
{
  int a = f(1);
  int b = g(1);
  (void)a;
  (void)b;
  return 0;
}

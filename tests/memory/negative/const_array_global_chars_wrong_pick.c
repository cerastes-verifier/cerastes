// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_global_chars.c
// Pins: pick(i) may return 200 (U[0]): ensures r == 0 || r >= 7 is true, but ensures r >= 201 fails at the return: the value rows of the unsigned cells are the listed ones
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const unsigned char U[4] = {200, 255, 0, 7};

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 201)
{
  return U[i];  // <- here
}

int main(void)
{
  int a = pick(1);
  (void)a;
  return 0;
}

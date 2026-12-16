// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0063 items 7 and 9 over the three character types (item 1): a static local array is a global with an implicit owns atom; its entry value is unknown (the function guards what it reads, as tests/memory/static_array_implicit_atom.c does for int), each call stores v + 1 and reads it back, main calls each function and one of them twice
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int next_c(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 100)
{
  static char c[3] = {0};
  int v = c[i];
  if (v < 0 || v > 99) {
    v = 0;
  }
  c[i] = v + 1;
  return c[i];
}


int next_s(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 100)
{
  static signed char c[3] = {0};
  int v = c[i];
  if (v < 0 || v > 99) {
    v = 0;
  }
  c[i] = v + 1;
  return c[i];
}


int next_u(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 100)
{
  static unsigned char c[3] = {0};
  int v = c[i];
  if (v < 0 || v > 99) {
    v = 0;
  }
  c[i] = v + 1;
  return c[i];
}

int main(void)
{
  int a = next_c(0);
  int b = next_s(1);
  int c = next_u(2);
  CERASTES_CHECK(1 <= a && a <= 100 && 1 <= b && b <= 100 && 1 <= c && c <= 100);
  int a2 = next_c(0);
  CERASTES_CHECK(1 <= a2 && a2 <= 100);
  return a - a + b - b + c - c + a2 - a2;
}

// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_array_global_list_forms.c
// Pins: the folded element A * B is 10: claimed 7 fails the check
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
enum { A = 2, B = 5 };
static const int E[5] = {A, B, A * B, -A, (int)sizeof(int)};
static const char Q[3] = {'a', 'b', 0};

int main(void)
{
  int x = E[2];
  int y = E[3];
  int z = E[4];
  char q = Q[1];
  CERASTES_CHECK(x == 7);  // <- here
  return (int)(x - x) + (int)(y - y) + (int)(z - z) + (int)(q - q);
}

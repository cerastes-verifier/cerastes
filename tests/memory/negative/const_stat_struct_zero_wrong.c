// expect: error check @ L22
// mode: c23
// c-only: C++ needs an initializer for a const object
// twin: tests/memory/const_stat_struct_zero.c
// Pins: an element of the zero object is 0
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct cfg {
  int n;
  int *p;
  int arr[2];
};

static const struct cfg Z;

int main(void)
{
  int *p = Z.p;
  CERASTES_CHECK(Z.n == 0 && p == NULL && Z.arr[0] == 0 && Z.arr[1] == 0);
  CERASTES_CHECK(Z.arr[1] == 1);  // <- here
  return Z.n + (p != NULL);
}

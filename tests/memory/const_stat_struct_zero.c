// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ needs an initializer for a const object
// Pins: C's `static const struct S z;` with no initializer: every leaf is zero (C only: C++ needs an initializer)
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
  return Z.n + (p != NULL);
}

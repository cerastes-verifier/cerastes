// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array of structures with a pointer member (a global's address, or null): the pointer is known, the pointee needs its own permission
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct ref {
  int *p;
  int n;
};

static int x = 3;
static const struct ref R[3] = {{&x, 1}, {NULL, 2}};

int main(void)
{
  CERASTES_CHECK(R[0].p == &x && R[1].p == NULL && R[2].p == NULL);
  CERASTES_CHECK(R[0].n == 1 && R[1].n == 2 && R[2].n == 0);
  *R[0].p = 7;
  CERASTES_CHECK(x == 7);
  return x - 7;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 5 (S15): `&g != NULL` and `&g == NULL` of a `const` structure of static storage written in code (an initializer, a condition): the block's address is not null
#include <cerastes.h>
#include <stddef.h>

struct box {
  int n;
  int a[2];
};

static const struct box g = {1, {2, 3}};

// The tests stand in macros: written in place the compilers warn that the comparison is constant (`-Waddress`)
#define IS_NULL(p) ((p) == NULL)
#define NOT_NULL(p) ((p) != NULL)

int main(void)
{
  int a = NOT_NULL(&g);
  int b = IS_NULL(&g);
  if (IS_NULL(&g)) {
    return 1;
  }
  int c = 0;
  if (NOT_NULL(&g)) {
    c = 1;
  }
  CERASTES_CHECK(a == 1 && b == 0 && c == 1);
  return a + b + c - 2;
}

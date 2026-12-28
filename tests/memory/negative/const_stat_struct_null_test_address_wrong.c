// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_null_test_address.c
// Pins: the null test of `&g` is false: a `check` that claims it true fails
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
  CERASTES_CHECK(a == 1 && b == 1 && c == 1);  // <- here
  return a + b + c - 2;
}

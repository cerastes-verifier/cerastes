// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_null_test_address.c
// Pins: M8 (record 0078 item 5): a null test of the address of a member, or of a member array by its name, which the front end folds to a constant
// Tags and lines as the front end reports them
#include <cerastes.h>
#include <stddef.h>

struct box {
  int n;
  int a[2];
};

static const struct box g = {1, {2, 3}};

int main(void)
{
  int a = &g.n != NULL;  // <- here
  int b = g.a == NULL;  // <- here
  return a + b - 1;
}

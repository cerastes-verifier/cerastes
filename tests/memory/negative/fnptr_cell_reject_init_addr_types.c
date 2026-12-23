// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_addr.c
// Pins: record 0076 item 3 (Audit C F2): the address of a cell of another function type as an element of an initializer (of a local and of a global cell) and as a `const` pointer local
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);
typedef int plain_fn(int x);

static int neg(int x)
{
  return x * 0 - 1;
}

struct holder {
  int k;
  first_fn **pp;
};

static plain_fn *c = neg;

int element_local(void)
{
  plain_fn *own = neg;
  [[maybe_unused]] struct holder h = {0, &own};  // <- here
  return 0;
}

int element_global(void)
    CERASTES_REQUIRES(cerastes_owns(c))
    CERASTES_ENSURES(cerastes_owns(c))
{
  [[maybe_unused]] struct holder h = {0, &c};  // <- here
  return 0;
}

int const_local(void)
    CERASTES_REQUIRES(cerastes_owns(c))
    CERASTES_ENSURES(cerastes_owns(c))
{
  first_fn **const lp = &c;  // <- here
  return lp != NULL;
}

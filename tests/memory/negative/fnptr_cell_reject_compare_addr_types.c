// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_addr.c
// Pins: record 0076 item 3 (Audit C F2): `==` against the address of a cell of another function type, in a body and in the contract of a function without a body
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

int in_body(first_fn **q)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns(c))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns(c))
{
  return q == &c;  // <- here
}

first_fn **conv(void)
    CERASTES_REQUIRES(cerastes_owns(c))
    CERASTES_ENSURES(r, r == &c && cerastes_owns(c));  // <- here

int in_contract(void)
    CERASTES_REQUIRES(cerastes_owns(c))
{
  first_fn **q = conv();
  return q != NULL;
}

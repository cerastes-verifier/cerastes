// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L42
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_same_type.c
// Pins: record 0076 item 3 (M8): a contract type and the plain type of its signature are two types, both ways, as an argument and as an initializer or an assigned value
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int take_plain(int (*g)(int))
{
  return g != NULL;
}

int take_first(first_fn *g)
{
  return g != NULL;
}

int contract_to_plain_argument(first_fn *f)
{
  return take_plain(f);  // <- here
}

int plain_to_contract_argument(int (*f)(int))
{
  return take_first(f);  // <- here
}

int contract_to_plain_initializer(first_fn *f)
{
  int (*g)(int) = f;  // <- here
  return g != NULL;
}

int plain_to_contract_assignment(int (*f)(int), first_fn *g)
{
  g = f;  // <- here
  return g != NULL;
}

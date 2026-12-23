// expect: rejected cerastes-annotation_mismatch @ L13
// expect: rejected cerastes-annotation_mismatch @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_spellings.c
// Pins: record 0076 items 1, 3: two declarations of one function give its parameter a contract type and the plain type of the signature, in either order: the front end accepts both, cerastes refuses
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int contract_first(limit_fn *p);
int contract_first(int (*p)(int x))  // <- here
{
  return p != NULL;
}

int plain_first(int (*p)(int x));
int plain_first(limit_fn *p)  // <- here
{
  return p != NULL;
}

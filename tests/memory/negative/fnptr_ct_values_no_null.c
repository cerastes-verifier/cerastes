// expect: error null-dereference @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 6: a call through a pointer of a contract type without `p != NULL`: the type's contract says nothing about the pointer's value
#include <cerastes.h>
#include <stddef.h>

typedef bool int_predicate(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x < 100);

bool unchecked(int_predicate *p)
{
  return p(1);  // <- here
}

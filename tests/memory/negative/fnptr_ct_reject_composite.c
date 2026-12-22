// expect: rejected cerastes-annotation_mismatch @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_typedef_twice.c
// Pins: record 0076 item 1: two declarations give one parameter two contract types of one signature, where the composite type holds one of them only: refused at the second
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 1);

void take(limit_fn *p);
void take(other_fn *p);  // <- here

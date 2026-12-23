// expect: rejected attr_redeclaration_mismatch @ L10
// expect: rejected attr_redeclaration_mismatch @ L13
// expect: rejected attr_redeclaration_mismatch @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_typedef_twice.c
// Pins: record 0076 item 12: a typedef written again with another list, without one, or with one where the first had none
#include <cerastes.h>

typedef int other_bound_fn(int x) CERASTES_REQUIRES(x >= 0);
typedef int other_bound_fn(int x) CERASTES_REQUIRES(x >= 1);  // <- here

typedef int dropped_fn(int x) CERASTES_REQUIRES(x >= 0);
typedef int dropped_fn(int x);  // <- here

typedef int added_fn(int x);
typedef int added_fn(int x) CERASTES_REQUIRES(x >= 0);  // <- here

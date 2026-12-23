// expect: rejected cerastes-annotation_side_effect @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 1: a type's clauses are checked as a function's are, on a type nothing uses too: a side effect in a type's `requires` is refused
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(x++ >= 0);  // <- here

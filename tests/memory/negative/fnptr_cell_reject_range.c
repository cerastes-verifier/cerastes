// expect: rejected cerastes-unsupported_annotation @ L18
// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 item 10 (C6): a range atom over `K **` and over a structure that holds a function pointer (UNSURE: the tag and the line)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

struct ops {
  unop_fn *cb;
};

void over_cells(unop_fn **t, int n)
    CERASTES_REQUIRES(cerastes_owns_range(t, n))  // <- here
{
}

void over_structs(struct ops *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))  // <- here
{
}

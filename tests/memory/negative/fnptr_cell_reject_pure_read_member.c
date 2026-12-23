// expect: rejected cerastes-pure_function @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_atoms.c
// Pins: record 0076 Not built (C6): a `pure` function that would read a function-pointer member (refused at its structure pointer parameter today)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

CERASTES_PURE bool has_cb(const struct ops *s) CERASTES_REQUIRES(cerastes_reads(s->cb)) { return s->cb != NULL; }  // <- here

int use(int x)
{
  return x;
}

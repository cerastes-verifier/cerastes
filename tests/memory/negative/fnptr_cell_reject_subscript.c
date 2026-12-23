// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L40
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: C9.4 (Part R): a subscript, pointer arithmetic and `++` over a `K **`, and a subscript of a pointer to a structure that holds a function pointer: write `*pp` and `s->cb` (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int subscript(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp))
{
  return pp[0] != NULL;  // <- here
}

int of_structure(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s))
{
  return s[0].cb != NULL;  // <- here
}

int arithmetic(int (**pp)(int))
{
  int (**q)(int) = pp + 1;  // <- here
  return q != NULL;
}

int increment(int (**pp)(int))
{
  pp++;  // <- here
  return pp != NULL;
}

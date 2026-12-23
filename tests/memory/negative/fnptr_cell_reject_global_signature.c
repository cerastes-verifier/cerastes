// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23
// c-only: the cast of a function's address is no constant expression in C++
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 item 4: a folded constant of a cast in a static initializer compares the routine's own signature with K's: refused (a verified run would call a `long (long)` function as `int (int)`)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static long wide(long x)
{
  return x;
}

static int (*g)(int) = (int (*)(int))wide;  // <- here

struct slot {
  int (*f)(int);
};

static struct slot s = {(int (*)(int))wide};  // <- here

int use(void)
{
  return g != NULL && s.f != NULL && wide(1) == 1;
}

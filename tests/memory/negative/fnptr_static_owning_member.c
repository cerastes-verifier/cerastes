// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_static_owning_not_escaped.c
// Pins: record 0076 "Not built" (until Part X): the same for a `static` structure with an `owning` member, which the function does not touch
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  CERASTES_OWNING int* q;
  int n;
};

int keep(void)
{
  static struct S s;  // <- here
  s.n = 1;
  return s.n;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}

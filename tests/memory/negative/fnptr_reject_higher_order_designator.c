// expect: rejected cerastes-unsupported_type @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a function that takes a function pointer, converted to a pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(void)
{
  int (*p)(int (*)(int), int) = apply;  // <- here
  return p != NULL;
}

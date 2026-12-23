// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a function type whose result is a function pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*(*f)(void))(int))  // <- here
{
  return f != NULL;
}

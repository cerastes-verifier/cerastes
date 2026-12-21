// expect: rejected cerastes-unsupported_type @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a function type whose parameter is a function pointer
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int (*)(int)))  // <- here
{
  return f != NULL;
}

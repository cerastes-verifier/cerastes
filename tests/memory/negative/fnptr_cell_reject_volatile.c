// expect: rejected cerastes-unsupported_type @ L13
// expect: rejected cerastes-unsupported_declaration @ L16
// expect: rejected cerastes-unsupported_type @ L27
// expect: rejected cerastes-unsupported_type @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_zero.c
// Pins: record 0076 item 9 (C6: as today): a `volatile` function-pointer global, member, `static` local and address-taken local stay refused (a new cell kind must not drop the qualifier)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*volatile hook)(int);  // <- here

struct ops {
  int (*volatile cb)(int);  // <- here
};

int member(void)
{
  struct ops a = {NULL};
  return 0;
}

int with_static(void)
{
  static int (*volatile p)(int);  // <- here
  return p != NULL;
}

int address_taken(void)
{
  int (*volatile x)(int) = NULL;  // <- here
  (void)&x;
  return 0;
}

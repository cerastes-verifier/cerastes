// expect: rejected bad_return_value_type @ L14
// mode: c++20
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 advisor (g): the same in C++ is the front end's error
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop *drop(unop const *t)
{
  return t;  // <- here
}

int use(void)
{
  return drop(NULL) != NULL;
}

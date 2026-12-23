// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
// Pins: 749: a global of type `K *const *`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop const *gp;  // <- here

int main(void)
{
  return gp != NULL;
}

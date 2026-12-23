// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 5: implementers with a pointer result that hand back nothing the caller must own (converted and not called: the result of a plain type cannot be used)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int *none(int *)
{
  return NULL;
}

static int cell;

int *global_cell(int *)
{
  return &cell;
}

int use(int c)
{
  int *(*f)(int *) = c != 0 ? none : global_cell;
  return f != NULL;
}

// expect: rejected cerastes-annotation_mismatch @ L15
// expect: rejected cerastes-annotation_mismatch @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 item 1: every declaration of a variable gives it the same function type, in either order (the front end accepts both); (UNSURE: whether the second declaration or the definition is the line named)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

extern first_fn *hook;
int (*hook)(int x);  // <- here

extern int (*other)(int x);
first_fn *other;  // <- here

int use(void)
{
  return hook != NULL && other != NULL;
}

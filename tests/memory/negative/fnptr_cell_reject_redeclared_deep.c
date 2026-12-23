// expect: rejected cerastes-annotation_mismatch @ L17
// expect: rejected cerastes-annotation_mismatch @ L19
// expect: rejected cerastes-annotation_mismatch @ L21
// expect: rejected cerastes-annotation_mismatch @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp_sites.c
// Pins: record 0076 item 1 (C2): a variable redeclared with another function type at depth 2 and 3, in either order, at file scope and by a block-scope `extern` (UNSURE: which declaration is the line named)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

extern first_fn **hook;
int (**hook)(int x);  // <- here
extern int (**other)(int x);
first_fn **other;  // <- here
extern first_fn ***deep;
int (***deep)(int x);  // <- here
int (**inner)(int x);

int use(void)
{
  extern first_fn **inner;  // <- here
  return hook != NULL && other != NULL && deep != NULL && inner != NULL;
}

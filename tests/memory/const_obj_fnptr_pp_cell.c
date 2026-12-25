// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (S15; question 1521; was `fnptr_cell_reject_pointer_to_const_cell.c`, 0076): a `const` function-pointer local whose address is taken is accepted, so a `K *const *` can point to it; `param` says its pointer is null or alive (question 1521), which its null test needs
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

// accepted since question 749
int param(int (*const *pp)(int))
    CERASTES_REQUIRES(pp == NULL || cerastes_live(pp))
{
  return pp != NULL;
}

int local(void)
{
  int (*const p)(int) = inc; int (*const *pp)(int) = &p;
  return pp != NULL;
}

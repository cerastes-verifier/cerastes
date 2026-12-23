// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (was a pin of the refusal): the owner has internal linkage and an exported function reaches it: its block travels with the trusted method
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void inner(void)
{
  CERASTES_OWNING static int* p = NULL;
  free(p);
  p = NULL;
}

void keep(void)
{
  inner();
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}

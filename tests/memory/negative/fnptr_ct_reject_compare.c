// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_framed.c
// Pins: record 0076 item 1 (0037 item 12): a contract type is read as a contract without a body: a result that states the identity of two pointers is refused at the comparison, though the only implementer has a body
#include <cerastes.h>
#include <stddef.h>

typedef bool same_fn(const char *a, const char *b)
    CERASTES_ENSURES(r, r == (a == b));  // <- here

bool same(const char *a, const char *b)
    CERASTES_ENSURES(r, r == (a == b))
{
  return a == b;
}

int use(void)
{
  same_fn *f = same;
  return f != NULL;
}

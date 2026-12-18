// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_null_compare.c
// Pins: the pointer to a literal is claimed to be null
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int is_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  return p == NULL;  // <- here
}

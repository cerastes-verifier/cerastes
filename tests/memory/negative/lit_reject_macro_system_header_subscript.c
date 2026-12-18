// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/lit_subscript_const.c
// Pins: the same macro subscripted (a pointer-free value site): the system file's literal is refused at the subscript too UNCERTAIN: the tag (the site's own)
// Pre-registered from record 0075 items 8 and 10 (question 637; Audit A's B1) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <paths.h>
#include <cerastes.h>
#include <stddef.h>
int p_first(void)
{
  return _PATH_DEVNULL[0];  // <- here
}

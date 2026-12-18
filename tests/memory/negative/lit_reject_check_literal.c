// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_subscript_const.c
// Pins: a literal in a check: refused (M8), as in a contract (the check-clause use that lit_subscript_const.c had moved here when D6 refused literals in annotations)
// Pre-registered from record 0075 item 9 (go-c1.md D6) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int second(void)
{
  CERASTES_CHECK("abc"[1] == 98);  // <- here
  return 0;
}

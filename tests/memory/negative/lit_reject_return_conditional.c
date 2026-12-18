// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a conditional of two literals as the initializer of a pointer local: item 10 names the literal itself, not an expression that selects one; refused. UNCERTAIN: it may instead be a constant Ref nothing is known of (a later read is then permission)
// Pre-registered from record 0075 item 10 (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int pick(int x)
{
  const char *p = x != 0 ? "abc" : "de";  // <- here
  return p[0];
}

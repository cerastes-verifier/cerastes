// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L23
// expect: frontend-warning set_but_not_used @ L12
// c-only: a computed `(void*)` null arm and `_Generic` are C
// twin: tests/scalar/sizeof_operand_types.c
// Pins: record 0084 C4 and C7, question 2026: the operand of `sizeof` inside a bound is judged by the same list as outside a bound, so an operand whose type the compilers see otherwise stays refused there
// (`sizeof(*(1 ? (void*)(0 && g) : p))` is 4 here and 1 in both binaries, the selection over a library bit-field 4 and 8 in gcc). Neither operand names a parameter or a local, which an older gate refuses there.
// Each claim is the front end's own, so only the refusal fails the test
#include <netinet/ip.h>
#include <cerastes.h>

static int g;
unsigned long of_a_null_arm(void) CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char b[sizeof(*(1 ? (void*)(0 && g) : (int*)0))];  // <- here
  return 4;
}

unsigned long of_a_selection(void) CERASTES_ENSURES(r, r == 4)
{
  // the selection over a library bit-field
  [[maybe_unused]]
  char b[sizeof(_Generic(((struct iphdr*)0)->ihl, unsigned int: (int)0, default: (long)0))];  // <- here
  return 4;
}

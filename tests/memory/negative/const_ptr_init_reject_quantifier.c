// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b) and item 9: a designation `gp == K` inside the function of a quantifier is refused (it reads a global in the quantified function)
// Pre-registered from record 0078 item 11 as an argument of `cerastes_forall` (refused `unsupported_annotation`: an argument that reads memory), before any run
// Corrected after the first run: in C the argument of a `bool` parameter was `forall_argument_mismatch`, so the designation stands in the quantified function; rows of both refusals
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
static const int *gp = K;

CERASTES_PURE static bool named(int i)
{
  return i != 0 || gp == K;  // <- here
}

void use(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_forall(named))  // <- here
    CERASTES_ENSURES(cerastes_reads(gp))
{
}

int main(void)
{
  return gp == NULL;
}

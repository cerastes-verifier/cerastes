// expect: rejected cerastes-string @ L9
// mode: c++20
// twin: tests/memory/lit_defarg_explicit.cpp
// Pins: a trusted-style byte-range routine (memcmp, redeclared with a literal default for its second `void *`) called without that argument: on frozen/c1b this verified (one block for every call; the byte-range route replaced the operand before the default's flag was read), on frozen/c1c it is refused like every other default literal, at the default's line, tag cerastes-string (the byte-range route registers with it). The refusal holds on every route that encodes an argument (record 0075 (g), amended). The harness checks tag and line only
// Pre-registered from record 0075 item 10 (g), a byte-range routine's void * (edg-backend-c3 report 2; the c1b hole) (Part C1), before any run: rejected cerastes-string at the default's line (UNCERTAIN until run on frozen/c1c; edg-backend-c3's probe b1_memcmp1.cpp reports exactly this)
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
extern "C" int memcmp(const void *a, const void *b = "a", size_t n = 1);  // <- here

int main()
{
  char a[1] = {'a'};
  int x = memcmp(a);
  int y = memcmp(a);
  CERASTES_CHECK(x == 0 && y == 0);
  return 0;
}

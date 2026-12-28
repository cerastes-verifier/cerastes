// expect: rejected cerastes-unsupported_expression @ L12
// c-only: `_Generic` is C
// twin: tests/memory/sizeof_operand_malloc.c
// Pins: record 0084 C7, question 2026: a block's size from a selection over a library bit-field: the front end takes `int` (4 bytes) where gcc 16 takes `long` (8 bytes), so gcc's program writes 8 bytes into a
// block of 4 (address sanitizer). The claim is the front end's own, so only the refusal fails the test
#include <stdlib.h>
#include <netinet/ip.h>
#include <cerastes.h>

int of_a_block_of_a_selection(void) CERASTES_ENSURES(r, r == 0)
{
  long* p = (long*)malloc(sizeof(_Generic(((struct iphdr*)0)->ihl, unsigned int: (long)0, default: (int)0)));  // <- here
  if (p == 0) {
    return 0;
  }
  *p = 1;
  free(p);
  return 0;
}

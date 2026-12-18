// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (c): `n * sizeof(char)` is `n * 1`: the product of a `size_t` count and the one-byte element size cannot overflow, so an unbounded `size_t` count verifies for each character type (for `int` the same program is heap_array_size_unbounded.c's `overflow`); the block is freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int by_size_char(size_t m)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(m * sizeof(char));
  free(p);
  return 0;
}

int by_size_signed(size_t m)
    CERASTES_ENSURES(r, r == 0)
{
  signed char *p = (signed char *)malloc(m * sizeof(signed char));
  free(p);
  return 0;
}

int by_size_unsigned(size_t m)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char *p = (unsigned char *)malloc(m * sizeof(unsigned char));
  free(p);
  return 0;
}

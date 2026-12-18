// expect: error invalid-free @ L22
// mode: c23, c++20
// twin: tests/memory/heap_char_uint8.c
// Pins: 0075 item 16 (a): a `uint8_t` block is an `unsigned char` counted block with one token: the second `free` finds none: `invalid-free` at the second call, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `invalid-free` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

int mul_u8(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 200)
{
  uint8_t *p = (uint8_t *)malloc(n * sizeof(uint8_t));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 200;
  int v = p[n - 1];
  free(p);
  free(p);  // <- here
  return v;
}

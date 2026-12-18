// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_nsizeof.c
// Pins: 0075 item 16 (d): a `calloc(n, sizeof(unsigned char))` block holds zeros, so the claim that its last slot is non-zero fails at the check, one error (the `unsigned char` view's own zero row, beside heap_char_calloc_claim_wrong.c's `char` one)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int zero_unsigned(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  unsigned char *p = (unsigned char *)calloc(n, sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  int last = p[n - 1];
  CERASTES_CHECK(last != 0);  // <- here
  free(p);
  return last;
}

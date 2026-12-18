// expect: error invalid-free @ L21
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_mul.c
// Pins: 0075 item 16 (b) and 0065 item 17: the second `free` of a character block finds no token: `invalid-free` at the second call, one error (as heap_array_double_free.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `invalid-free` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int mul_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  char *p = (char *)malloc(n * sizeof(char));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  free(p);  // <- here
  return v;
}

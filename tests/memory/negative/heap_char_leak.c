// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_mul.c
// Pins: 0075 item 16 (b) and 0065 item 17 (leaks are one token per block): an `n * sizeof(char)` block that is never freed on the path where `malloc` succeeded: `leak` at the function's closing brace, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `leak` at the closing brace, one error (as heap_array_leak.c)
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
  return v;
}  // <- here

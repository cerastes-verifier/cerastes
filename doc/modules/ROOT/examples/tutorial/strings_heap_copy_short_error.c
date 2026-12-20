// expect: error permission @ L19
// mode: c23, c++20
// The buffer may hold fewer than the four bytes of "abc": the call needs room for the terminator too.
// Derived from tests/memory/negative/heap_char_strcpy_short.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int copy_in(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *buf = (char *)malloc(n);
  if (buf == NULL) {
    return -1;
  }
  strcpy(buf, "abc");
  free(buf);
  return 0;
}
// end::source[]

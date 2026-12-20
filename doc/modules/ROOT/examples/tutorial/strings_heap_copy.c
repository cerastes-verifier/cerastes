// expect: verified
// expect: native-ok
// mode: c23, c++20
// A heap buffer of n characters: allocate, copy a string into it, use it, free it.
// Derived from tests/memory/heap_char_strcpy_into.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int copy_in(int n)
    CERASTES_REQUIRES(4 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *buf = (char *)malloc(n);
  if (buf == NULL) {
    return -1;
  }
  strcpy(buf, "abc");
  size_t len = strlen(buf);
  CERASTES_CHECK(len == 3);
  free(buf);
  return (int)len;
}
// end::source[]

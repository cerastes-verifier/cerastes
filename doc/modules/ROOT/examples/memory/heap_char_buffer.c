// expect: verified
// expect: native-ok
// mode: c23, c++20
// A heap buffer of n characters, in the three spellings malloc(n), malloc(n * sizeof(char)) and calloc(n, 1); the calloc block reads as zero.
// Derived from tests/memory/heap_char_malloc_bare.c, heap_char_malloc_mul.c and heap_char_calloc_n1.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int bare(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

int times_size(int n)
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
  return v;
}

int zeroed(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int first = p[0];
  int last = p[n - 1];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}
// end::source[]

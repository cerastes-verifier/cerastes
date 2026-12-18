// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (c) (the count's rows, record 0022): the count of a bare `malloc(n)`, a product `n * sizeof(char)`, a `calloc(n, 1)` and a written `(size_t)n` cast, in every integer type the count can have (`int`, `long long`, `size_t`, `unsigned`, `unsigned long long`, `short`), each with the bound that makes the conversion safe (none for `unsigned`); each allocates and frees. Its twins: heap_char_negative_count.c, heap_char_count_sum_overflow.c
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: seven counted allocations in one unit (the view is shared per (routine, pointee, counted): `malloc` and `calloc` are two views)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int by_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}

int by_ll(long long n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}

int by_size_t(size_t n)
    CERASTES_REQUIRES(n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  free(p);
  return 0;
}

int by_unsigned(unsigned u)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(u);
  free(p);
  return 0;
}

int by_ull_product(unsigned long long n)
    CERASTES_REQUIRES(n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n * sizeof(char));
  free(p);
  return 0;
}

int by_short_calloc(short s)
    CERASTES_REQUIRES(0 <= s)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)calloc(s, 1);
  free(p);
  return 0;
}

int by_written_cast(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc((size_t)n);
  free(p);
  return 0;
}

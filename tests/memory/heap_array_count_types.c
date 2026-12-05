// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 16 and trap T9 (the count's conversion and the product keep record 0022's rows, before the view): every integer type of the count with the bound that makes the product and the conversion safe: `int`, `size_t`, `unsigned` (no bound: `u * 4UL` cannot reach 2^64), `short`, `unsigned long long`, `long long`, a written `(size_t)n` cast, a sum `(n + 1)` and a typedef of the element type (`myint`, skipped to `int`, beside `sizeof(int)` for a `myint *`); each allocates and frees. Its twins fail at the product or the conversion without the bound: heap_array_negative_count.c, heap_array_size_unbounded.c, heap_array_count_short_unbounded.c, heap_array_count_cast_unbounded.c, heap_array_count_sum_unbounded.c, heap_array_count_ll_unbounded.c
// Pre-registered from record 0065 item 16 (the accepted count is any integer expression that is not a product: the amendment of 2026-12-04) and the encoder's wanted tests (edg/tests-wanted.md D and E), before any run; verifies in both modes, each function a block of `n` slots; UNSURE: (a) the front end puts the product under a generated cast to `size_t` for `unsigned long long` and `short` counts and the encoder looks through it (edg-backend-2's probe), (b) the time (ten counted allocations in one unit: the view is shared per (routine, pointee, counted))
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int myint;

int by_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

int by_size_t(size_t n)
    CERASTES_REQUIRES(n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

int by_unsigned(unsigned u)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(u * sizeof(int));
  free(p);
  return 0;
}

int by_short(short s)
    CERASTES_REQUIRES(0 <= s)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(s * sizeof(int));
  free(p);
  return 0;
}

int by_ull(unsigned long long n)
    CERASTES_REQUIRES(n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

int by_ll(long long n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

int by_written_cast(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc((size_t)n * sizeof(int));
  free(p);
  return 0;
}

int by_sum(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc((n + 1) * sizeof(int));
  free(p);
  return 0;
}

int by_typedef(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  myint *p = (myint *)malloc(n * sizeof(myint));
  free(p);
  return 0;
}

int by_typedef_and_int(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, r == 0)
{
  myint *p = (myint *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

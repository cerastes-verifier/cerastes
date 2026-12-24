// expect: rejected cerastes-unsupported_declaration @ L40
// mode: c23, c++20
// twin: tests/memory/static_local_ext_keeps_mutual.c
// Pins: record 0076 item 19 (question 828): two functions of this file pass `&s` to each other and one of them returns it, which `where` returns in turn, so the address of `s` leaves without a permission and `s` is not handed out, while the program has a declared-only function with an output. Its other file has `get` return the address that `where` gave, so `CERASTES_CHECK(s == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

static int* odd_step(int* p, int n)
    CERASTES_REQUIRES(cerastes_live(p) && 0 <= n)
    CERASTES_ENSURES(r, (r == NULL || r == p) && cerastes_live(p))
    CERASTES_DECREASES(n);

static int* even_step(int* p, int n)
    CERASTES_REQUIRES(cerastes_live(p) && 0 <= n)
    CERASTES_ENSURES(r, (r == NULL || r == p) && cerastes_live(p))
    CERASTES_DECREASES(n)
{
  if (n > 0)
  {
    return odd_step(p, n - 1);
  }
  return NULL;
}

static int* odd_step(int* p, int n)
{
  if (n > 0)
  {
    return even_step(p, n - 1);
  }
  return p;
}

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  return even_step(&s, 5);
}

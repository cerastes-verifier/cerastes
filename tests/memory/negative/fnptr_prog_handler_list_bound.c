// expect: error out-of-bounds @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_prog_handler_list.c
// Pins: R4: the count may be five
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct chain
{
  unop h[4];
  int n;
};

static int run_all(const struct chain *c, int x)
    CERASTES_REQUIRES(cerastes_reads(*c) && 0 <= c->n && c->n <= 5)
    CERASTES_ENSURES(cerastes_reads(*c))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= c->n && c->n <= 5)
  CERASTES_DECREASES(c->n - i)
  while (i < c->n)
  {
    if (c->h[i] != NULL)  // <- here
    {
      x = c->h[i](x);
    }
    i++;
  }
  return x;
}

static void add(struct chain *c, unop f)
    CERASTES_REQUIRES(cerastes_owns(*c) && 0 <= c->n && c->n <= 4)
    CERASTES_ENSURES(cerastes_owns(*c) && 0 <= c->n && c->n <= 4)
{
  if (c->n < 4)
  {
    c->h[c->n] = f;
    c->n++;
  }
}

int main(void)
{
  struct chain c = {{NULL}, 0};
  add(&c, inc);
  add(&c, dec);
  return run_all(&c, 7) == 7;
}

// expect: error fold @ L40
// expect: error uninitialized @ L40
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_null.c
// Pins: record 0076 item 24: a `malloc`ed block's member was never written: the clause `== NULL` is not read from an unwritten cell
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct handler {
  int (*cb)(int);
  int fired;
};

CERASTES_PREDICATE bool idle(struct handler *h)
{
  return cerastes_owns_block(h) && h->cb == NULL;
}

CERASTES_PREDICATE bool armed(struct handler *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static struct handler *handler_create(void)
    CERASTES_ENSURES(r, idle(r))
{
  struct handler *h = (struct handler *)malloc(sizeof(struct handler));
  if (h == NULL) {
    abort();
  }
  h->fired = 0;
  CERASTES_FOLD(idle(h));  // <- here
  return h;
}

static void handler_set(struct handler *h, int (*f)(int))
    CERASTES_REQUIRES(idle(h) && f != NULL)
    CERASTES_ENSURES(armed(h))
{
  CERASTES_UNFOLD(idle(h));
  CERASTES_CHECK(h->cb == NULL);
  h->cb = f;
  CERASTES_FOLD(armed(h));
}

static int handler_fire(struct handler *h, int x)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, armed(h))
{
  CERASTES_UNFOLD(armed(h));
  int r = h->cb(x);
  CERASTES_FOLD(armed(h));
  return r;
}

static void handler_clear(struct handler *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(idle(h))
{
  CERASTES_UNFOLD(armed(h));
  h->cb = NULL;
  CERASTES_FOLD(idle(h));
}

static void handler_destroy(struct handler *h)
    CERASTES_REQUIRES(idle(h))
{
  CERASTES_UNFOLD(idle(h));
  free(h);
}

int main(void)
{
  struct handler *h = handler_create();
  handler_set(h, inc);
  int r = handler_fire(h, 1);
  handler_clear(h);
  handler_destroy(h);
  return r > 0 ? 0 : 1;
}

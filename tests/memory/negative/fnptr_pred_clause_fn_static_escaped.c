// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_static.c
// Pins: record 0076 item 24: a function that a clause names is converted and so escaped (item 8 (a)): a call through a pointer that this unit does not know may reach it, and its `static` local is unknown after that call
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

typedef void hook_fn(void);

hook_fn *get_hook(void)
    CERASTES_ENSURES(1 == 1);

[[maybe_unused]] static int tick(int x)
{
  static int n;
  hook_fn *hook = get_hook();
  n = x;
  if (hook != NULL) {
    hook();
  }
  CERASTES_CHECK(n == x);  // <- here
  return n;
}

[[maybe_unused]] CERASTES_PREDICATE static bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == tick;
}

void touch([[maybe_unused]] struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_FOLD(holder(h));
}

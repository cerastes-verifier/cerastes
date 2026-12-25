// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 24: the control of `negative/fnptr_pred_clause_fn_static_escaped.c`: no clause names `tick`, so no function of another file can reach its `static` local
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
  CERASTES_CHECK(n == x);
  return n;
}

[[maybe_unused]] CERASTES_PREDICATE static bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

void touch([[maybe_unused]] struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_FOLD(holder(h));
}

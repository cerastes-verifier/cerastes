// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 9 and 1: a callback kept in a heap structure with a contract type that owns a pointer parameter, fired on the structure's own member
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef void handler_fn(int *state)
    CERASTES_REQUIRES(cerastes_owns(*state) && *state < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*state) && *state == cerastes_old(*state) + 1);

struct button {
  handler_fn *on_click;
  int clicks;
};

static void count_click(int *state)
    CERASTES_REQUIRES(cerastes_owns(*state) && *state < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*state) && *state == cerastes_old(*state) + 1)
{
  *state += 1;
}

static void click(struct button *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->on_click != NULL && b->clicks < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*b) && b->on_click == cerastes_old(b->on_click) && b->clicks == cerastes_old(b->clicks) + 1)
{
  b->on_click(&b->clicks);
}

int main(void)
{
  struct button *b = (struct button *)malloc(sizeof(struct button));
  if (b == NULL) {
    return 1;
  }
  b->on_click = count_click;
  b->clicks = 0;
  click(b);
  click(b);
  CERASTES_CHECK(b->clicks == 2);
  free(b);
  return 0;
}

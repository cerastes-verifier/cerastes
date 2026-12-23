// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0076 item 9, 0006 item 6 (question 747): a function with no body but with a contract takes a structure that holds a callback: `reads` lends it, so the caller keeps the callback's value and calls it
#include <cerastes.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
  int n;
};

static void leaf(void)
{
}

void look(const struct box *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(cerastes_reads(*t));

void caller(void)
{
  struct box b = {leaf, 1};
  look(&b);
  CERASTES_CHECK(b.cb == leaf);
  b.cb();
}

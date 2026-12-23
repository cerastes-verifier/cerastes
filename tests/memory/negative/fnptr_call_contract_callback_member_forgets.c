// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_call_contract_callback_member.c
// Pins: 0076 item 9, 0037: the twin of fnptr_call_contract_callback_member.c: after the call that takes `owns(*t)` and gives it back the callback's old value is not known
#include <cerastes.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
  int n;
};

static void leaf(void)
{
}

void poke(struct box *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t));

void caller(void)
{
  struct box b = {leaf, 1};
  poke(&b);
  CERASTES_CHECK(b.cb == leaf);  // <- here
}

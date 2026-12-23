// expect: rejected cerastes-call_without_contract @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_call_contract_callback_member.c
// Pins: 0006 item 6, 0011 item 5 (question 747): 0076 item 9: a function with no body and no contract that takes a structure holding a callback is not callable: it may store another function into `b.cb` (accepted before the fix)
#include <cerastes.h>

typedef void fn_t(void);

struct box {
  fn_t *cb;
  int n;
};

static void leaf(void)
{
}

void ext(struct box *t);

void caller(void)
{
  struct box b = {leaf, 1};
  ext(&b);  // <- here
  b.cb();
}

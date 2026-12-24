// expect: rejected cerastes-call_in_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/static_local_ext_pure_calls_pure.c
// Pins: the body of a `pure` function that nothing applies converts an internal function to a pointer. Another file calls `peek()()` from its `get`: `CERASTES_CHECK(*p == 3)` verified where `*p` is 5
// Written for record 0076 item 8 (questions 834) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

static int* slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

typedef int* slot_fn(void);

[[cerastes::pure]] slot_fn* peek(void)
{
  return slot;  // <- here
}

int main(void)
{
  int* p = slot();
  int* g = get();
  *p = 3;
  *g = 5;
  CERASTES_CHECK(*p == 3);
  return *p == 3 ? 0 : 1;
}

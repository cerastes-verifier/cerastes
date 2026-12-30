// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/static_local_ext_dispatcher_block_stays.c
// Pins: the block that a call through the function type returns holds what was written to it, five, so a claim of three
// is refused
// Pre-registered (M4.8 session 1, pairs) before this file's first run: 1 error, `check` at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int* maker_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));

int where(void)
{
  static int s = 3;
  return s;
}

int* make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  int* p = (int*)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = 0;
  return p;
}

int use_maker(maker_fn* f)
    CERASTES_REQUIRES(f != NULL)
{
  int* p = f();
  *p = 5;
  int v = where();
  CERASTES_CHECK(*p == 3);  // <- here
  free(p);
  return v < 10 ? 0 : 1;
}

int main(void)
{
  return use_maker(make);
}

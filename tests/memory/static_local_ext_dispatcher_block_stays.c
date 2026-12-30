// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 824): a function type with an implementer that returns a heap block, beside a
// `static` local that no function hands out: the block is read and written by the caller
// Pre-registered (M4.8 session 1, pairs) from the record, before this file's first run: verifies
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
  CERASTES_CHECK(*p == 5);
  free(p);
  return v < 10 ? 0 : 1;
}

int main(void)
{
  return use_maker(make);
}

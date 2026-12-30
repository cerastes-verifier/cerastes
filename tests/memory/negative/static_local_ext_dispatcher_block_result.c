// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_dispatcher_block_stays.c
// Pins: record 0076 item 19 (question 824), a function type with an implementer: the dispatcher and `fnptr_ext_<k>` of the
// type give a heap block in their `ensures`, so a handed-out `static` local of this file is refused at its declaration
// Pre-registered (M4.8 session 1, pairs) from a probe of this program on the frozen base, before this file's first run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int* maker_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;  // <- here
  return &s;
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
  int* q = where();
  *q = 3;
  *p = 5;
  CERASTES_CHECK(*q == 3);
  free(p);
  return 0;
}

int main(void)
{
  return use_maker(make);
}

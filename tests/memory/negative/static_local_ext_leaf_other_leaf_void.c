// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_leaf.c
// Pins: record 0076 item 19, "The leaf case asks for one type" (question 821, the owner's (a)): the wrong program. The other file holds `int* get_int(void) { void* p = where(); return p; }`, so `a` is the address of `s`, which is that of `c`: `*a = 0` changes `q->c`, the check is false and the binary returns 0, yet the cover listed the `int` leaf `k` alone and the check verified. The local is refused
// Pre-registered before the code of question 821 (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct st
{
  unsigned char c;
  int k;
};

int* get_int(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;  // <- here
  return &s;
}

int use(void)
{
  int* a = get_int();
  struct st* q = where();
  q->c = 1;
  *a = 0;
  CERASTES_CHECK(q->c == 1);
  return q->c;
}

// expect: error function-type:postcondition @ L24
// expect: error function-type:postcondition @ L31
// expect: error function-type:postcondition @ L43
// expect: error function-type:postcondition @ L49
// mode: c23
// c-only: a C++ `auto` function-pointer local is refused (fnptr_reject_auto_cpp.cpp)
// twin: tests/memory/fnptr_ct_spellings_c.c
// Pins: record 0076 item 1: C23's `auto`, `typeof(p)` and `typeof(T)` keep the contract where a function is converted to them: one implementer per spelling that returns one more than the type allows
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);

int bad_auto(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_typeof_value(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_typeof_type(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_typeof_local(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }

int by_auto(limit_fn *p)
{
  auto q = p;
  q = bad_auto;  // <- here
  return q != NULL;
}

int by_typeof_value(limit_fn *p)
{
  typeof(p) q = p;
  q = bad_typeof_value;  // <- here
  return q != NULL;
}

int by_typeof_type(typeof(limit_fn) *p)
{
  return p != NULL;
}

int by_typeof_local(limit_fn *p)
{
  typeof(limit_fn) *q = p;
  q = bad_typeof_local;  // <- here
  return q != NULL;
}

int use(void)
{
  return by_typeof_type(bad_typeof_type);  // <- here
}

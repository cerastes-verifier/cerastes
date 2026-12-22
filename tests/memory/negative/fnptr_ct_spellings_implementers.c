// expect: error function-type:postcondition @ L58
// expect: error function-type:postcondition @ L69
// expect: error function-type:postcondition @ L70
// expect: error function-type:postcondition @ L71
// expect: error function-type:postcondition @ L72
// expect: error function-type:postcondition @ L73
// expect: error function-type:postcondition @ L74
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_spellings.c
// Pins: record 0076 item 1: each spelling of the type keeps the contract where a function is converted to it: seven implementers that return one more than the type allows, each converted through one spelling (a lost contract would report nothing there)
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);

typedef limit_fn alias_fn;
typedef limit_fn *limit_ptr;

int bad_star(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_plain(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_alias(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_pointer_typedef(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_const_pointer_typedef(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_typeof(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }

int bad_typeof_type(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }

int by_star(limit_fn *p)
{
  return p != NULL;
}

int by_plain(limit_fn p)
{
  return p != NULL;
}

int by_alias(alias_fn *p)
{
  return p != NULL;
}

int by_pointer_typedef(limit_ptr p)
{
  return p != NULL;
}

int by_const_pointer_typedef(const limit_ptr p)
{
  return p != NULL;
}

int by_typeof(limit_fn *p)
{
  __typeof__(p) q = p;
  q = bad_typeof;  // <- here
  return q != NULL;
}

int by_typeof_type(__typeof__(limit_fn) *p)
{
  return p != NULL;
}

int use(void)
{
  int a = by_star(bad_star);  // <- here
  int b = by_plain(bad_plain);  // <- here
  int c = by_alias(bad_alias);  // <- here
  int d = by_pointer_typedef(bad_pointer_typedef);  // <- here
  int e = by_const_pointer_typedef(bad_const_pointer_typedef);  // <- here
  int f = by_typeof_type(bad_typeof_type);  // <- here
  return a && b && c && d && e && f;
}

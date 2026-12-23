// expect: error function-type:postcondition @ L60
// expect: error function-type:postcondition @ L66
// expect: error function-type:postcondition @ L67
// expect: error function-type:postcondition @ L68
// expect: error function-type:postcondition @ L69
// twin: tests/memory/fnptr_ct_spellings_cpp.cpp
// Pins: record 0076 item 1: the C++ spellings keep the contract where a function is converted to them: one implementer per spelling that returns one more than the type allows
#include <cerastes.h>
#include <cstddef>

namespace outer
{
typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);
} // namespace outer

extern "C" {
typedef int c_limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);
}

namespace user
{
using outer::limit_fn;
} // namespace user

namespace shortcut = outer;

int bad_qualified(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_using(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_namespace_alias(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_extern_c(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }
int bad_decltype(int x) CERASTES_ENSURES(r, r == 11) { (void)x; return 11; }

bool by_qualified(outer::limit_fn *p)
{
  return p != nullptr;
}

bool by_using(user::limit_fn *p)
{
  return p != nullptr;
}

bool by_namespace_alias(shortcut::limit_fn *p)
{
  return p != nullptr;
}

bool by_extern_c(c_limit_fn *p)
{
  return p != nullptr;
}

bool by_decltype(outer::limit_fn *p)
{
  decltype(p) q = p;
  q = bad_decltype;  // <- here
  return q != nullptr;
}

bool use()
{
  bool a = by_qualified(bad_qualified);  // <- here
  bool b = by_using(bad_using);  // <- here
  bool c = by_namespace_alias(bad_namespace_alias);  // <- here
  bool d = by_extern_c(bad_extern_c);  // <- here
  return a && b && c && d;
}

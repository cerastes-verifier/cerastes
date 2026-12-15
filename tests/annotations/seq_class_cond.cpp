// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`c ? s : t`): both arms the class, in a body and in a contract, and a member called on the conditional
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_cond_wrong_arm.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> pick(int c, cerastes::seq<int> s, cerastes::seq<int> t)
    CERASTES_ENSURES(r, (c != 0 && r == s) || (c == 0 && r == t))
{
  return c ? s : t;
}

CERASTES_PURE bool cond_in_contract(int c, cerastes::seq<int> s, cerastes::seq<int> t)
    CERASTES_REQUIRES(c != 0)
    CERASTES_ENSURES(r, r)
{
  return (c ? s : t) == s && (c ? s : t).size() == s.size();
}

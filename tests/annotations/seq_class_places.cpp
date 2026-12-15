// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the places of item 3 with the class): a `pure` function's parameter and result, its `ensures` over a result of the class type (`r == s + cerastes::seq<int>(x)`), a function's `requires` and `ensures` that apply it, a `check` over its result; an element and the size of an application
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_places_ensures_wrong.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> append(cerastes::seq<int> s, int x)
    CERASTES_ENSURES(r, r == s + cerastes::seq<int>(x) && r.size() > s.size())
{
  return s + cerastes::seq<int>(x);
}

CERASTES_PURE bool append_facts(cerastes::seq<int> s, int x)
    CERASTES_ENSURES(r, r)
{
  return append(s, x)[s.size()] == x && append(s, x).first(s.size()) == s;
}

void use_append([[maybe_unused]] int x)
    CERASTES_REQUIRES(append(cerastes::seq<int>(), x).size() == 1)
    CERASTES_ENSURES(append(cerastes::seq<int>(1), x)[1] == x)
{
  CERASTES_CHECK(append(cerastes::seq<int>(1, 2), x)[2] == x);
  CERASTES_CHECK(append(cerastes::seq<int>(), 5) == cerastes::seq<int>(5));
}

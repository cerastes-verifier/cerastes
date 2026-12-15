// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`empty()` is `size() == 0`): on a parameter, on `seq()`, on a construction with an element, on a sum
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_empty_wrong.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool empty_facts(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r)
{
  return s.empty() == (s.size() == 0) && cerastes::seq<int>().empty() && !cerastes::seq<int>(1).empty() && !(s + cerastes::seq<int>(1)).empty();
}

void empty_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>().empty());
  CERASTES_CHECK(!cerastes::seq<int>(1, 2).empty());
  CERASTES_CHECK((cerastes::seq<int>() + cerastes::seq<int>()).empty());
}

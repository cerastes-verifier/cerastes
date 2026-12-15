// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_cond.cpp
// Pins: 0074 item 12 (`c ? s : t`): the conditional is `t` only when `c` is 0
// Pre-registered from record 0074 (Part X), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool second_arm(int c, cerastes::seq<int> s, cerastes::seq<int> t)
    CERASTES_ENSURES(r, r)
{
  return (c ? s : t) == t;  // <- here
}

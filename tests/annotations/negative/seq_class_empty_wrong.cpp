// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (`empty()`): a sequence that may hold elements is not empty
// Pre-registered from record 0074 (Part X), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool is_empty(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r)
{
  return s.empty();  // <- here
}

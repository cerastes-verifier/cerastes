// expect: error overflow @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_first_last.cpp
// Pins: 0074 item 12 (d): `last(n)` with `n` possibly past the length and the length bounded above: the unsigned subtraction `size() - n` fails its `overflow` row (the row `n <= size()`), never `out-of-bounds` (P92b's last_d.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `overflow` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_n(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(s.size() < 1000000)
{
  return s.last(n);  // <- here
}

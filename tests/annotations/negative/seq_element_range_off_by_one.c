// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_element_range_param.c
// Pins: 0074 item 4 (strengthened postcondition, off by one): the bound of a `signed char` element is 127, not 126
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int signed_range(cerastes_seq(signed char) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, -128 <= r && r <= 126)
{
  return cerastes_seq_at(s, 0);  // <- here
}

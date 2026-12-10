// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_concat.c
// Pins: 0074 item 2: a strengthened postcondition: the concatenation is as long as its first part
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool as_long(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(cerastes_seq_concat(a, b)) == cerastes_seq_len(a);  // <- here
}

// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_cond.c
// Pins: 0074 item 2: `c ? s : t` is `t` only when `c` is 0
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool second_arm(int c, cerastes_seq(int) s, cerastes_seq(int) t)
    CERASTES_ENSURES(r, r)
{
  return (c ? s : t) == t;  // <- here
}

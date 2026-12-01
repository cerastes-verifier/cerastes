// expect: rejected cerastes-pure_function @ L8
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3.c
// Pins: 0064 item 14 (Part F) and item 13 (Three dimensions): a `pure` function with a row parameter int a[][2][3] stays rejected (pure_function: a parameter has a type a contract cannot hold, decision 0062); the tag is the pure-function reader's, not the encoder's
// Pre-registered from audit round A3's probe n1/m04_pure.c (alone, both modes, snapshot c260a8b0; measured, not from the record alone), before any run on the joined build: pure_function at the function's line
#include <cerastes.h>

CERASTES_PURE int pf(int a[][2][3], int n)  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
{
  return a[0][0][0];
}

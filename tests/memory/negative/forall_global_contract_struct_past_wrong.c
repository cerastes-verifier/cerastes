// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_struct.c
// Pins: 0082 item 11 (F3), the carrier of a framing row of a leaf class of a global array of structures dropped from f__wf: `past` requires the clause over four elements of three, and the ensures' clause over three keeps the ghost in use, so that only the framing row of the requires reports it
// Written by mutator-carriers as the carrier of a fault planted in the emitted Viper (record 0082 item 11); the row was written before the file's first run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

struct P v[3];

int past(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(x_pos, v, 4)) // <- past
    CERASTES_ENSURES(r, cerastes_reads(v) && cerastes_forall(x_pos, v, 3))
{
  return 1;
}

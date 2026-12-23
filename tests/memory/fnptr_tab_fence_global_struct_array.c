// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_cell_reject_global_array_of_struct.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

static struct ops table[2];

int main(void)
{
  return table[0].k;
}

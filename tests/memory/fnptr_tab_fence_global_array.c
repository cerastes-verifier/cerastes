// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_cell_reject_global_array.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*table[2])(int);

int main(void)
{
  return table[0] != NULL;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): an out parameter over an opaque structure that this file defines: the header's atom owns the pointer's own cell
#include <stddef.h>
#include "headers/own_text_structure_out_pointer.h"

struct widget {
  int n;
};

int widget_open(struct widget **out)
{
  *out = NULL;
  return 0;
}

int main(void)
{
  struct widget *p = NULL;
  [[maybe_unused]] int got = widget_open(&p);
  return 0;
}

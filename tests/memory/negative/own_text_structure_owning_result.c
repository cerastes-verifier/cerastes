// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `CERASTES_OWNING` result over a structure this file defines: the caller's size is not the callee's
#include <stdlib.h>
#include "../headers/own_text_structure_owning_result.h"

struct widget {  // <- here
  int n;
  int m;
};

struct widget *widget_new(void)
{
  return (struct widget *)calloc(1, sizeof(struct widget));
}

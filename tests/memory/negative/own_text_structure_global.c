// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_member_own_contract.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): an `owning` global of the header that its contract owns, over a structure this file defines
#include <stddef.h>
#include "../headers/own_text_structure_global.h"

struct widget {  // <- here
  int n;
  int m;
};

struct widget *own_text_global CERASTES_OWNING;

void global_keep(void)
{
  if (own_text_global != NULL)
  {
    own_text_global->m = 1;
  }
}

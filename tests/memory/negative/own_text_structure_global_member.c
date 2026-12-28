// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_member_own_contract.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): an `owning` global of the header that its contract owns, a structure of this file behind its `owning` member
#include <stddef.h>
#include "../headers/own_text_structure_global_member.h"

struct widget {  // <- here
  int n;
  int m;
};

struct handle *own_text_holder CERASTES_OWNING;

void holder_keep(void)
{
  if (own_text_holder->in != NULL)
  {
    own_text_holder->in->m = 1;
  }
}

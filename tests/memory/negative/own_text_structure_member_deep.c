// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_uncovered_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a structure of this file behind two `owning` members of header structures
#include "../headers/own_text_structure_member_deep.h"

struct widget {  // <- here
  int n;
  int m;
};

void handle_set(struct handle *h, int k)
{
  struct mid *q = h->mid;
  struct widget *p = q->in;
  p->n = k;
  p->m = k;
}

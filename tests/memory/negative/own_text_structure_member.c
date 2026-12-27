// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_plain_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a structure of this file as the pointee of an `owning` member of a header's structure that the header's contract owns
#include "../headers/own_text_structure_member.h"

struct widget {  // <- here
  int n;
  int m;
};

void handle_set(struct handle *h, int k)
{
  struct widget *p = h->in;
  p->n = k;
  p->m = k;
}

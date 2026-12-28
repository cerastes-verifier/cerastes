// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_body.c
// Pins: question 842 (record 0076, "Amended by S18"): a header that ends inside `<%`, the structure finished below the include with another member
#include <stdlib.h>
#include "../headers/own_text_digraph.h"  // <- here
int b; %>;

void put(struct s *p)
{
  p->a = 1;
  p->b = 1;
  free(p);
}

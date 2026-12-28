// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/own_text_structure_member_own_contract.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `h->in != nullptr` dropped from the precondition: the body writes through a pointer that may be null
#include "../headers/own_text_structure_member_own_contract.h"

struct widget {
  int n;
  int m;
};

void handle_set(struct handle *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && h->in == cerastes_old(h->in))
{
  struct widget *p = h->in;
  p->m = 1;  // <- here
}

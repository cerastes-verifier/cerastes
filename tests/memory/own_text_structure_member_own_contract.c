// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `owning` member to a structure of this file, reached by this file's own contract: its own (items 27 and 29)
#include "headers/own_text_structure_member_own_contract.h"

struct widget {
  int n;
  int m;
};

void handle_set(struct handle *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && h->in != nullptr)
    CERASTES_ENSURES(cerastes_owns(*h) && h->in == cerastes_old(h->in))
{
  struct widget *p = h->in;
  p->m = 1;
}

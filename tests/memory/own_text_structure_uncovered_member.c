// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): an `owning` member to a structure of this file that no atom and no marker of the header's contracts covers
#include <stddef.h>
#include "headers/own_text_structure_uncovered_member.h"

struct widget {
  int n;
};

void pass_on(struct handle *h)
    CERASTES_REQUIRES(cerastes_live(h) && h != nullptr)
    CERASTES_ENSURES(cerastes_live(h))
{
  handle_pass(h);
}

int main(void)
{
  struct handle h = {NULL};
  pass_on(&h);
  return 0;
}

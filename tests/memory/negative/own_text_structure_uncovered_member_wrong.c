// expect: error precondition @ L23
// mode: c23, c++20
// twin: tests/memory/own_text_structure_uncovered_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header's precondition `h != nullptr` is violated
#include <stddef.h>
#include "../headers/own_text_structure_uncovered_member.h"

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
  handle_pass(NULL);  // <- here
  return 0;
}

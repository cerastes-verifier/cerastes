// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/own_text_structure_plain_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the check of the member that this body has just written is inverted
#include <stddef.h>
#include "../headers/own_text_structure_plain_member.h"

struct widget {
  int n;
};

void handle_keep(struct handle *h)
{
  h->in = NULL;
  CERASTES_CHECK(h->in != NULL);  // <- here
}

int main(void)
{
  struct handle h = {NULL};
  handle_keep(&h);
  return 0;
}

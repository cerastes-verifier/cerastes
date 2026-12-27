// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's contract owns a header structure whose plain pointer member points to a structure of this file
#include <stddef.h>
#include "headers/own_text_structure_plain_member.h"

struct widget {
  int n;
};

void handle_keep(struct handle *h)
{
  (void)h;
}

int main(void)
{
  struct handle h = {NULL};
  handle_keep(&h);
  return 0;
}

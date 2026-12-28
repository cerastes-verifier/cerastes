// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's contract macro that this file invokes over its own structure: this file's own contract
#include "headers/own_text_structure_owned.h"

struct widget {
  int n;
};

void widget_set(struct widget *w)
    OWN_TEXT_OWNED(w)
{
  w->n = 1;
}

int main(void)
{
  return 0;
}

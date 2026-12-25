// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/static_header_predicate.c
// Pins: record 0076 item 8, question 841: `unfold` gives the header's function, so the negated comparison fails
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_predicate.h"

struct holder *holder_new(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(armed(h));
  return h;
}

int main(void)
{
  struct holder *h = holder_new();
  CERASTES_UNFOLD(armed(h));
  CERASTES_CHECK(h->cb != inc);  // <- here
  free(h);
  return 0;
}

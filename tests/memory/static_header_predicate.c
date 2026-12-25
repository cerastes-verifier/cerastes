// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a header's predicate over its own `static inline` function stays usable: a predicate over an instance is not entered outside a C++ `inline` function
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_predicate.h"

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
  CERASTES_CHECK(h->cb == inc);
  free(h);
  return 0;
}

// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_inline_predicate.h:L16
// twin: tests/memory/static_header_predicate.c
// Pins: record 0076 item 8, question 841: a C++ `inline` function's contract reaches the header's `static inline` function through a predicate, which is entered there
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_inline_predicate.h"

int main(void)
{
  struct holder *h = create();
  CERASTES_UNFOLD(armed(h));
  CERASTES_CHECK(h->cb == inc);
  free(h);
  return 0;
}

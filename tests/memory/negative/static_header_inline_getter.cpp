// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_inline_getter.h:L22
// twin: tests/memory/static_header_predicate.c
// Pins: record 0076 item 8, question 841: a C++ `inline` function's contract reaches the header's `static inline` function through a getter
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_inline_getter.h"

int main(void)
{
  struct holder *h = create();
  CERASTES_CHECK(is_inc(h));
  CERASTES_UNFOLD(armed(h));
  free(h);
  return 0;
}

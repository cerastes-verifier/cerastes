// expect: rejected cerastes-unsupported_annotation @ L6
// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// A `#define` and a typedef above the include of the program's own header: each would change what the header says, so each is refused.
// tag::source[]
#define N 3
typedef int count_t;
#include "../../../../../tests/annotations/headers/own_text_value.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] count_t v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
// end::source[]

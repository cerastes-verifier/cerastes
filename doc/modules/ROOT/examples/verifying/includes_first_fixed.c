// expect: verified
// expect: native-ok
// mode: c23, c++20
// The way out: a small header holds the `#define` and includes the other, and the file includes that one first.
// tag::source[]
#include "../../../../../tests/annotations/headers/own_text_config_wrapper.h"

typedef int count_t;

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

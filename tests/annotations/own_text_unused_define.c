// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` above the include that no file of the run names or expands
#define OWN_TEXT_LOCAL_SIZE 3
#include "headers/own_text_api.h"

int cap(void)
{
  return OWN_TEXT_LOCAL_SIZE;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}

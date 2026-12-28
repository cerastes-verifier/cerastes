// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a contract macro's alias defined in one header and used in another
#include "headers/own_text_alias_user.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 842 (record 0076, "Amended by S18"): `using namespace std;` below the includes
#include <cstddef>
#include "headers/own_text_api.h"

using namespace std;

int cap(void)
{
  return 3;
}

int main()
{
  [[maybe_unused]] size_t n = 3;
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}

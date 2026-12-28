// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ always defines _GNU_SOURCE, so the macro above is another program there
// Pins: question 842 (record 0076, "Amended by S18"): a feature-test macro in a file that includes no user header: unchanged
#define _GNU_SOURCE
#include <limits.h>
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == PATH_MAX)
{
  return PATH_MAX;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 4096);
  return 0;
}

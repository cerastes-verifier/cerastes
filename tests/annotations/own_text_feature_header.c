// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ always defines _GNU_SOURCE
// Pins: question 842 (record 0076, "Amended by S18"): a feature-test macro in a header that the file includes first: the way out of a macro above a user header
#include "headers/own_text_feature.h"
#include "headers/own_text_path_bound.h"

int cap(void)
{
  return PATH_MAX;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 4096);
  return 0;
}

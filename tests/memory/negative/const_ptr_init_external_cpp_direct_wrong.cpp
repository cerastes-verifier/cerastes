// expect: error check @ L17
// mode: c++20
// twin: tests/memory/const_ptr_init_external_cpp_direct.cpp
// Pins: record 0078 item 11 (b): K stays known where `gp` is unknown (external) or reached by the escape rule: a wrong value of K is found
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
const int *gp = K;
static const int *gq = K;
const int **pp = &gq;

int main()
{
  int a = K[1];
  CERASTES_CHECK(a == 3);  // <- here
  return a - 2;
}

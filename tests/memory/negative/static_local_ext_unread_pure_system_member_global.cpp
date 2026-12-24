// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20
// twin: tests/memory/static_local_ext_pure_constant_local.cpp
// Pins: the body of a `pure` function that nothing applies changes a global through a system template's static member that holds its address. Another file's `tick` calls
// `peek`: `CERASTES_CHECK(gx == 3)` verified where `gx` is 5
// Written for record 0076 item 8 (question 834) after the re-read of Part S2 found it (edg-backend-g)
#include <cerastes.h>
#include <stddef.h>
#include <type_traits>

static int gx;

extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { int* const* q = &std::integral_constant<int*, &gx>::value; **q = 5; return 0; }  // <- here

int main()
{
  gx = 3;
  tick();
  CERASTES_CHECK(gx == 3);
  return gx == 3 ? 0 : 1;
}

// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20
// twin: tests/memory/struct_array_by_value.c
// Pins: owed by the pin move 11: a structured binding is refused at its use (upstream changed them twice, e88c89dc43 and 3071f65c42)
#include <cerastes.h>

struct pair {
  int a;
  int b;
};

int first(void)
{
  pair s{1, 2};
  auto [a, b] = s;
  return a;  // <- here
}

// expect: rejected spec_only_not_alone @ L13
// expect: rejected spec_only_not_alone @ L14
// expect: rejected spec_only_not_alone @ L15
// expect: rejected spec_only_not_alone @ L16
// expect: rejected spec_only_not_alone @ L17
// mode: c23, c++20
// twin: tests/annotations/ghost_int_chain.c
// Pins: record 0074 item 13 (the pin move): a ghost statement with an attribute, a GNU attribute or `__extension__` beside it does not stand alone
#include <cerastes.h>

int f(int x)
{
  [[deprecated, cerastes::ghost(int a = 0)]];  // <- same_list
  __attribute__((unused)) [[cerastes::ghost(int b = 0)]];  // <- gnu_before
  [[cerastes::ghost(int c = 0)]] __attribute__((unused));  // <- gnu_behind
  __extension__ [[cerastes::ghost(int d = 0)]];  // <- extension
  [[cerastes::ghost(int e = 0)]] [[maybe_unused]];  // <- list_behind
  return x;
}

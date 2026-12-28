// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_define_below.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` whose name no header spells: a header pastes it together in an enumerator that its contract names
#define LIMIT 3  // <- here
#include "../headers/own_text_paste_enum.h"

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

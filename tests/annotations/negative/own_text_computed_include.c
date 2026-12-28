// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_define_below.c
// Pins: question 842 (record 0076, "Amended by S18"): a computed `#include` as the last opener: the `#define` above it is refused as above a written one
#define N 3  // <- here
#define OWN_TEXT_HEADER "../headers/own_text_value.h"
#include OWN_TEXT_HEADER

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

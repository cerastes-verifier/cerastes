// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_extern_c_header.c
// Pins: question 842 (record 0076, "Amended by S18"): a header whose brackets balance in its raw text only through a skipped group
#include "../headers/own_text_open_skipped.h"  // <- here
3)]];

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

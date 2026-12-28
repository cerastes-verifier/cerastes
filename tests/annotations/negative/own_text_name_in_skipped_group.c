// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_unused_define.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` above the include whose name stands in a header only in a skipped group: the rule reads skipped groups too
#define OWN_TEXT_SKIPPED 3  // <- here
#include "../headers/own_text_skipped_name.h"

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

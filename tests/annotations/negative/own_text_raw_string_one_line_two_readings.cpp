// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c++20
// twin: tests/annotations/own_text_raw_string_in_define.cpp
// Pins: question 842 (record 0076, "Amended by S18"; item 25, "One reading") with a raw literal that stays on one line, so that the rule of question 2037 does not answer first: behind `0'$'` the readings of the odd literal differ on whether the next
// line is a directive or stands in a comment. g++ and clang++ read the raw literal and include the header
#include <cerastes.h>
#define OWN_TEXT_UNSEEN_STR 0'$' R"(' /* )"
#include "../headers/own_text_api.h"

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
// */

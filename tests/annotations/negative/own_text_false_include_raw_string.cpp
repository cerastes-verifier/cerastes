// expect: rejected cerastes-ambiguous_source_text @ L7
// mode: c++20
// twin: tests/annotations/own_text_raw_string_in_define.cpp
// Pins: question 2037 (record 0084, question 2025's third case): refused at the `#define` whose raw string literal goes over a line's end; before, at line 8, because two readings of the literal differ in a directive line (question 842, record 0076 item 25, "One reading"), which own_text_raw_string_one_line_two_readings.cpp pins now; the mark `<- here` below is at the older rule's line
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
#define OWN_TEXT_UNSEEN_Q 0'$' R"('
# /*  // <- here
)"
OWN_TEXT_DROP(
#include "../headers/own_text_dropped.h"
)
# /* x */ include "../headers/own_text_only_defines.h"

int cap(void)
{
  return 4;
}

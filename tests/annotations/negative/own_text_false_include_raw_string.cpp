// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c++20
// twin: tests/annotations/own_text_raw_string_in_define.cpp
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): the same where a C++ raw string holds the comment's opener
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

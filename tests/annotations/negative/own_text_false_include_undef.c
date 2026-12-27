// expect: rejected cerastes-unsupported_annotation @ L9
// expect: frontend-warning nested_comment @ L9
// mode: c23, c++20
// twin: tests/annotations/own_text_digit_separator.c
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): the same with a hidden `#undef` of a header's macro that the next header tests
#include <cerastes.h>
#include "../headers/own_text_push_base.h"
#define OWN_TEXT_UNSEEN_Q 0'$' /* '
# /*/  // <- here
#undef N
# /* x */ include "../headers/own_text_ifdef.h"

int cap(void)
{
  return 4;
}

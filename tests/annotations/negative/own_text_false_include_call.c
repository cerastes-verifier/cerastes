// expect: rejected cerastes-unsupported_annotation @ L9
// expect: frontend-warning nested_comment @ L9
// mode: c23, c++20
// twin: tests/annotations/own_text_apostrophe_comment.c
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): the same with a call of this file's macro around an include, which drops the header's contract
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
#define OWN_TEXT_UNSEEN_Q 0'$' /* '
# /*/  // <- here
OWN_TEXT_DROP(
#include "../headers/own_text_dropped.h"
)
# /* x */ include "../headers/own_text_only_defines.h"

int cap(void)
{
  return 4;
}

// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/annotations/own_text_literal_after_blank.c
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): `0'$ /* '` on a `#define` line is a literal in one and a comment's opener in the other, which hides the `#include` below
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
#define OWN_TEXT_UNSEEN_Q 0'$ /* '
OWN_TEXT_DROP(
#include "../headers/own_text_dropped.h"  // <- here
) // */
#include "../headers/own_text_only_defines.h"

int cap(void)
{
  return 4;
}

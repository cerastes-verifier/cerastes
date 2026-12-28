// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/annotations/own_text_literal_in_define.c
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): the same literal on a `#elif` line that no one evaluates
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
#if 1
#elif 0'$ /* '
#endif  // <- here
OWN_TEXT_DROP(
#include "../headers/own_text_dropped.h"
) // */
#include "../headers/own_text_only_defines.h"

int cap(void)
{
  return 4;
}

// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c++20
// twin: tests/annotations/own_text_raw_string_in_define.cpp
// Pins: question 842 (record 0076, "Amended by S18"): a raw string literal on a `#define` line holds a comment's opener
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
#define OWN_TEXT_UNSEEN_STR R"(" /* )"
OWN_TEXT_DROP(  // <- here
#include "../headers/own_text_dropped.h"
) // */
#include "../headers/own_text_only_defines.h"

int cap(void)
{
  return 4;
}

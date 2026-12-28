// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_gnu_source_no_user_header.c
// Pins: question 842 (record 0076, "Amended by S18"): a `#define` of the header's include guard: the whole header, its contract included, is skipped
#define OWN_TEXT_GUARDED_H  // <- here
#include "../headers/own_text_guarded.h"

int cap(void)
{
  return 4;
}

// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/annotations/own_text_alias_in_c_file.c
// Pins: question 842 (record 0076, "Amended by S18"): an invocation of this file's macro around an include: the header's contract is its argument and vanishes
#include <cerastes.h>
#define OWN_TEXT_DROP(...)
OWN_TEXT_DROP(  // <- here
#include "../headers/own_text_dropped.h"
)

int cap(void)
{
  return 4;
}

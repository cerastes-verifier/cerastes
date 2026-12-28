// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/annotations/own_text_includes_first.c
// Pins: question 842 (record 0076, "Amended by S18"): the primary file includes itself: it is read once
#ifndef OWN_TEXT_ONCE
#define OWN_TEXT_ONCE
#include <cerastes.h>
#include "../headers/own_text_plain_contract.h"
#include "own_text_self_include.c"  // <- here
int cap(void)
    CERASTES_ENSURES(r, r == 3)
{
  return 3;
}
#endif

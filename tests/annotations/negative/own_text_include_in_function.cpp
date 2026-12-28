// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c++20
// twin: tests/annotations/own_text_includes_first.c
// Pins: question 842 (record 0076, "Amended by S18"): a header included in a function body: a body opened around an include (a contract there is refused already)
int main()  // <- here
{
#include "../headers/own_text_body.h"
  return OWN_TEXT_BODY_CAP - 3;
}

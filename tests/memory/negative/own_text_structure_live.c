// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_callback_own.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `cerastes_live` over a structure this file defines: refused more widely than the hole needs (record 0076 item 30)
#include "../headers/own_text_structure_live.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_seen(struct widget *w)
{
}

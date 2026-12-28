// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_owned_macro.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): refused as a listed limit (item 30): the `*` of the atom is the header's text, used over this file's own structure; the way out is `cerastes_owns_block(p)`, whose argument is this file's (own_text_structure_owned_macro.c)
#include "../headers/own_text_structure_owns_all.h"

struct widget {  // <- here
  int n;
};

void widget_set(struct widget *w)
    OWN_TEXT_OWNS_ALL(w)
{
  w->n = 1;
}

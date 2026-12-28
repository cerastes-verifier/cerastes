// expect: rejected cerastes-unsupported_annotation @ L6
// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/annotations/own_text_x_macro_in_header.c
// Pins: question 842 (record 0076, "Amended by S18"): an X-macro list configured above the include of the list: refused though the file itself reads the list (1717)
#define X(a) a,  // <- here
enum color {  // <- here
#include "../headers/own_text_colors.def"
#undef X
};

int main(void)
{
  return (int)OWN_TEXT_RED;
}

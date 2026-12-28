// expect: rejected cerastes-unsupported_annotation @ L5
// mode: c23, c++20
// twin: tests/annotations/own_text_last_header_defines.c
// Pins: question 842 (record 0076, "Amended by S18"): a data file included in the middle of an initializer: refused though no contract depends on it (1720)
static const int t[] = {  // <- here
#include "../headers/own_text_table.inc"
};

int main(void)
{
  return t[0] - 1;
}

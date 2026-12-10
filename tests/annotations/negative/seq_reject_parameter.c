// expect: rejected cerastes-sequence @ L9
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (home M8): a parameter of sequence type of an ordinary (non-`pure`) function is refused
// Pre-registered from record 0074 (Part A), before any run: one rejection `sequence` at the function
#include <cerastes.h>
#include <stddef.h>

int takes_sequence(cerastes_seq(int) s)  // <- here
{
  (void)s;
  return 0;
}

// expect: rejected cerastes-sequence @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (home M8): a result of sequence type of an ordinary function is refused
// Pre-registered from record 0074 (Part A), before any run: one rejection `sequence` at the function
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

cerastes_seq(int) returns_sequence(void)  // <- here
{
  abort();
}

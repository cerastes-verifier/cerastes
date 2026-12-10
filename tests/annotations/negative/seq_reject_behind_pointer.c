// expect: rejected cerastes-sequence @ L9
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (home M8): a sequence behind a pointer is refused (a pointer to a sequence parameter)
// Pre-registered from record 0074 (Part A), before any run: one rejection `sequence` at the function
#include <cerastes.h>
#include <stddef.h>

void through_pointer(cerastes_seq(int) *p)  // <- here
{
  (void)p;
}

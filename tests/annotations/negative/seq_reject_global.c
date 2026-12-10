// expect: rejected cerastes-sequence @ L9
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (home M8): a global of sequence type is refused
// Pre-registered from record 0074 (Part A), before any run: one rejection `sequence` at the declaration
#include <cerastes.h>
#include <stddef.h>

cerastes_seq(int) g_items;  // <- here

int use_global(void)
{
  return 0;
}

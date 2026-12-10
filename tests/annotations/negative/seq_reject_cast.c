// expect: rejected cerastes-sequence @ L12
// expect: rejected cerastes-sequence @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2 (every other conversion of a sequence is refused): a sequence cast to an integer and a pointer cast to a sequence, in annotations
// Pre-registered from record 0074 (Part A), before any run: two rejections `sequence`, one per cast; EDG may refuse a cast between a pointer and a function pointer before the back end does (then `frontend-error`: question 160)
#include <cerastes.h>
#include <stddef.h>

void cast_to_integer(void)
{
  CERASTES_CHECK((long)cerastes_seq_empty(int) == 0);  // <- here
}

void cast_from_pointer(const int *p)
{
  CERASTES_CHECK(cerastes_seq_len((cerastes_seq(int))p) == 0);  // <- here
}

// expect: rejected cerastes-sequence @ L13
// expect: rejected cerastes-sequence @ L18
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8; P92 section 5, rows r7, r9, r12): `sizeof` of the class in code and a local array of it are refused by place, as a local is
// Pre-registered from record 0074 (Part X), before any run: two rejections `sequence`, one per use (provisional until report 2: the line of `sizeof` may be the function's)
#include <cerastes.h>
#include <stddef.h>

int size_of_class(void)
{
  return (int)sizeof(cerastes::seq<int>);  // <- here
}

void array_of_class(void)
{
  [[maybe_unused]] cerastes::seq<int> a[2];  // <- here
}

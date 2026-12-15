// expect: rejected cerastes-sequence @ L12
// expect: rejected cerastes-sequence @ L18
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8): a parameter and a result of the class type of an ordinary (non-`pure`) function are refused
// Pre-registered from record 0074 (Part X), before any run: two rejections `sequence`, one per declaration
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int takes_sequence(cerastes::seq<int> s)  // <- here
{
  (void)s;
  return 0;
}

cerastes::seq<int> returns_sequence(void)  // <- here
{
  abort();
}

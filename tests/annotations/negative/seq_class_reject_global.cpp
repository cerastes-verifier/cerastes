// expect: rejected cerastes-sequence @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8): a global of the class type is refused
// Pre-registered from record 0074 (Part X), before any run: one rejection `sequence` at the global
#include <cerastes.h>
#include <stddef.h>

cerastes::seq<int> g_items;  // <- here

int use_global(void)
{
  return 0;
}

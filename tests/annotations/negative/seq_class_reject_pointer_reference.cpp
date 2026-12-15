// expect: rejected cerastes-sequence @ L11
// expect: rejected cerastes-unsupported_type @ L17
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8): a pointer to the class and a reference to it are refused (the only reference to the class is the header's copy members' argument)
// Pre-registered from record 0074 (Part X), before any run: two rejections `sequence`, one per declaration (provisional: today's reader says `unsupported_type` for both: P92 section 5). Corrected after the first look at frozen/x2 (question 160): the pointer is `sequence` @ L11, the reference parameter keeps the existing `unsupported_type` (decisions 0012, 0018, 0043: a reference type is refused for every type before the class is read), @ L17
#include <cerastes.h>
#include <stddef.h>

int through_pointer(cerastes::seq<int>* p)  // <- here
{
  (void)p;
  return 0;
}

int through_reference(const cerastes::seq<int>& r)  // <- here
{
  (void)r;
  return 0;
}

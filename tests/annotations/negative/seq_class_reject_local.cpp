// expect: rejected cerastes-sequence @ L13
// expect: rejected cerastes-sequence @ L18
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8; the class is a sequence only as a `pure` function's parameter or result, a lemma's parameter and a ghost local): an ordinary local of the class type is refused, default-initialized and with a `{}` initializer
// Pre-registered from record 0074 (Part X), before any run: two rejections `sequence`, one per declaration (edg-backend-x report 1 section 7, provisional until its report 2; today's reader reads a class local unread: P92 section 5)
#include <cerastes.h>
#include <stddef.h>

void local_default(void)
{
  [[maybe_unused]] cerastes::seq<int> s;  // <- here
}

void local_with_initializer(void)
{
  [[maybe_unused]] cerastes::seq<int> t = {};  // <- here
}

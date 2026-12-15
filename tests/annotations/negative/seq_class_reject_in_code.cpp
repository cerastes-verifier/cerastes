// expect: rejected cerastes-spec_call_in_code @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (the class's routines are specification routines): a member call in an ordinary body is refused as `cerastes_seq_len_` is (the construction it needs for an object is the encoder's `sequence`, behind this)
// Pre-registered from record 0074 (Part X), before any run: one rejection `spec_call_in_code` at the call line (edg-backend-x report 1 section 5: R4a reports it at the member; whether the encoder also reports the construction at the same line is a question-160 candidate)
#include <cerastes.h>
#include <stddef.h>

int in_code(void)
{
  return (int)cerastes::seq<int>().size();  // <- here
}

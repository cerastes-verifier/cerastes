// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_pointer_to_namespace_type.h:L10
// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_pointer_to_namespace_type.h:L11
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a pointer whose pointee type stands in an unnamed namespace: the type has no linkage at depth
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_pointer_to_namespace_type.h"

int main(void)
{
  T t = {1};
  slot = &t;
  bump();
  CERASTES_CHECK(slot == nullptr);
  return 0;
}

// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/const_ptr_init_header_designate.h:L8
// mode: c23
// c-only: a C header's `static const` object
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: in a designation `&K` is an address, so a header's contract that says `gp == &K` of the header's `static const int K` is refused (question 841 does not cover it)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected at the header's `requires`; UNSURE: the tag (question 841's `unsupported_annotation` or the address's `unsupported_expression`)
// Corrected after the first run of the built code: question 841's refusal of a header's contract over a name each file has for itself
#include "../headers/const_ptr_init_header_designate.h"

const int *gp = &limit;

int main(void)
{
  return 0;
}

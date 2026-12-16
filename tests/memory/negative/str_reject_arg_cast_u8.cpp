// expect: rejected cerastes-unsupported_expression @ L18
// mode: c++20
// twin: tests/memory/str_char_types.c
// Pins: 0075 item 6 and decision 0012 (auditor-report-5, probe t2_cast.cpp p15): a cast of a pointer as a string argument ((const unsigned char *)c8buf) is refused by the pointer-conversion rule, whatever the element types
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes (auditor-report-5), before any run on frozen/b2 (the probes are in audb2/p/): rejected with the tag decision 0012's rule prints (unsupported_expression) at the cast
#include <cerastes.h>
#include <stddef.h>

void f_uc(const unsigned char *s)
    CERASTES_REQUIRES(cerastes::string(s))
{
  (void)s;
}

void probe(void)
{
  char8_t c8buf[4] = {97, 98, 99, 0};
  f_uc((const unsigned char *)c8buf);  // <- here
}

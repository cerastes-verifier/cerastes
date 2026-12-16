// expect: rejected cerastes-string @ L16
// mode: c++20
// twin: tests/memory/str_char_types.c
// Pins: 0075 item 3 (A4, Audit B should-fix 1, fixed on frozen/b2: the character test reads the EDG type, not the interned VIR name): a const char8_t pointer with an atom is refused (UTF element types are M8) although a string parameter of unsigned char (the same cell) was declared before it in the file
// Pre-registered from the orchestrator's message after Audit B (auditor-report-3 should-fix 1 and 2), before any run on frozen/b2 (the category is the auditor's probe on frozen/b1: see the report)
#include <cerastes.h>
#include <stddef.h>

void uses_uchar(const unsigned char *s)
    CERASTES_REQUIRES(cerastes::string(s))
{
  (void)s;
}

size_t c8len(const char8_t *s)
    CERASTES_REQUIRES(cerastes::string(s))  // <- here
{
  (void)s;
  return 0;
}

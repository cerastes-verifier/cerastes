// expect: rejected cerastes-string @ L15
// mode: c++20
// twin: tests/memory/str_char_types.c
// Pins: 0075 item 3 (A4, Audit B should-fix 1): a const char8_t pointer with an atom is refused with char8_t named first as well (the same refusal in the other order)
// Pre-registered from the orchestrator's message after Audit B (auditor-report-3 should-fix 1 and 2), before any run on frozen/b2 (the category is the auditor's probe on frozen/b1: see the report)
#include <cerastes.h>
#include <stddef.h>

void uses_c8(const char8_t *s)
{
  (void)s;
}

size_t c8len(const char8_t *s)
    CERASTES_REQUIRES(cerastes::string(s))  // <- here
{
  (void)s;
  return 0;
}

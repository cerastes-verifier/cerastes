// expect: rejected cerastes-unsupported_expression @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_str_edit.c
// Pins: an implementer that needs `cerastes_owns_string` where the type gives `cerastes_string`
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef void look_fn(char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

static void writes(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
}

int use(void)
{
  look_fn *f = writes;  // <- here
  return f != NULL;
}

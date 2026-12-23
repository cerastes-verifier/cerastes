// expect: error function-type:postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_str_declared_only.c
// Pins: a declared-only implementer that promises less than the type
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

int elsewhere(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b));

int use(const char *x)
    CERASTES_REQUIRES(cerastes_string(x))
    CERASTES_ENSURES(r, cerastes_string(x) && 0 <= r && r <= 1)
{
  compare_fn *f = elsewhere;  // <- here
  return f(x, "abc");
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a declared-only implementer with the type's strings: accepted, its contract trusted as at a direct call
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

int elsewhere(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

int use(const char *x)
    CERASTES_REQUIRES(cerastes_string(x))
    CERASTES_ENSURES(r, cerastes_string(x) && 0 <= r && r <= 1)
{
  compare_fn *f = elsewhere;
  return f(x, "abc");
}

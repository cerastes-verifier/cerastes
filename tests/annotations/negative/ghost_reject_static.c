// expect: rejected spec_only_static_local @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 14 (viii) and 15: a ghost local with a storage class (`static`): the fork refuses it (EDG's error `spec_only_static_local`, before cerastes's own check); `extern` and `thread_local` are the same error
// Pre-registered from record 0074 (Part G), before any run: one EDG error `spec_only_static_local` at the marked line (the tag is the fork's `ec_spec_only_static_local`; the first run may find the front end prints it with another tag); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(static int g = 0);  // <- here
  return x;
}

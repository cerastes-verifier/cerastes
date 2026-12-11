// expect: rejected spec_only_name_in_code @ L17
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 14 (iv) (the fork): real code naming a ghost local is an error in every context (here an `if` condition): EDG's error `spec_only_name_in_code`, before cerastes's own sweep
// Pre-registered from record 0074 (Part G), before any run: one EDG error `spec_only_name_in_code` at the marked line (the fork's `ec_spec_only_name_in_code`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int real(int v)
{
  return v;
}

int f(int x)
{
  CERASTES_GHOST(int g = x);
  if (g > 0) {  // <- here
    return 1;
  }
  return 0;
}

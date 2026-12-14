// expect: rejected spec_only_starts_with_attribute @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: `[[noreturn]]` as the first token of a lemma, in C++ (EDG: spec-only code cannot start with an attribute; C23 adds a warning, so the C file runs in C23 only)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `spec_only_starts_with_attribute` at the marked line (`[[noreturn]]` as the first token of a lemma, in C++ (EDG: spec-only code cannot start with an attribute; C23 adds a warning, so the C file runs in C23 only)). UNSURE: none: the tag is what frozen/l1 printed (EDG #3625). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA([[noreturn]] void nr(int x) { })  // <- here

int keep(int x)
{
  return x;
}

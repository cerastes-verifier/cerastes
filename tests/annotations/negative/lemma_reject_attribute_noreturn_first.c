// expect: rejected spec_only_starts_with_attribute @ L11
// expect: frontend-warning exp_declaration @ L11
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: `[[noreturn]]` as the first token of a lemma (EDG: spec-only code cannot start with an attribute)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_starts_with_attribute` at the marked line (`[[noreturn]]` as the first token of a lemma (EDG: spec-only code cannot start with an attribute)). UNSURE: the EDG tag `spec_only_starts_with_attribute` (the fork's own error for a leading attribute); both modes print it at the lemma's line. A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA([[noreturn]] void nr(int x) { })  // <- here

int keep(int x)
{
  return x;
}

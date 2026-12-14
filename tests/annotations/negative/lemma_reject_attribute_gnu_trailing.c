// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a trailing GNU attribute on a lemma (the edg-backend's R8 and its Q-C: positive identification of the routine's attributes, `requires`/`ensures`/`decreases` and the one ghost mark; EDG accepts it, probe `pr/r04`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a trailing GNU attribute on a lemma (the edg-backend's R8 and its Q-C: positive identification of the routine's attributes, `requires`/`ensures`/`decreases` and the one ghost mark; EDG accepts it, probe `pr/r04`)). UNSURE: the edg-backend's Q-C default (refuse) was not yet answered; if the orchestrator answers accept this file is retired, not re-expected. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void gn(int x) __attribute__((unused)) { })  // <- here

int keep(int x)
{
  return x;
}

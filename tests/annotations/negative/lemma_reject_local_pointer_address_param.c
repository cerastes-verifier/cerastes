// expect: rejected cerastes-ghost @ L14
// expect: frontend-warning declared_but_not_referenced @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a pointer local initialized by the address of a lemma's parameter (item 16 (c): an address is refused, M8; it would make the parameter a memory cell)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a pointer local initialized by the address of a lemma's parameter (item 16 (c): an address is refused, M8; it would make the parameter a memory cell)). UNSURE: as `lemma_reject_local_address.c` (the address of a local): the parameter's address may be refused by the address-taken rule at the same line. A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  int *q = &x;  // <- here
})

int keep(int x)
{
  return x;
}

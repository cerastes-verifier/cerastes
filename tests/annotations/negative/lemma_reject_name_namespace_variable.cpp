// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (b): a lemma whose name a variable at namespace scope also has (item 16 (b): "every routine and variable"; the edg-backend's R3 and its Q-A: file, namespace and class scope variables count, locals and parameters do not)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma whose name a variable at namespace scope also has (item 16 (b): "every routine and variable"; the edg-backend's R3 and its Q-A: file, namespace and class scope variables count, locals and parameters do not)). UNSURE: the answer to the edg-backend's Q-A (default: refuse); if the orchestrator answers the narrower reading this file is retired, not re-expected. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

namespace ns {
int lem = 0;
}

CERASTES_LEMMA(void lem(int x) { })  // <- here

int keep(int x)
{
  return x;
}

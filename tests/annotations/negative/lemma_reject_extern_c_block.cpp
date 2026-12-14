// expect: rejected cerastes-ghost @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a lemma inside an `extern "C" { }` block (item 16 (f): fail closed, M8; the lemma's name linkage in the IL is `C++` there, the reader tests the linkage-spec block that brackets it)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma inside an `extern "C" { }` block (item 16 (f): fail closed, M8; the lemma's name linkage in the IL is `C++` there, the reader tests the linkage-spec block that brackets it)). UNSURE: the line (the lemma's) and that the reader reaches the linkage-spec block (the edg-backend's Q-B: it stops and reports if the IL does not reach it; then this pin is the finding). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

extern "C" {
CERASTES_LEMMA(void ec(int x) { })  // <- here
}

int keep(int x)
{
  return x;
}

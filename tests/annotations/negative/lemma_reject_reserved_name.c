// expect: rejected cerastes-annotation_reserved_library @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 and decision 0046 (the reserved names): a lemma named like a function of the C library (`abort`) is refused, `annotation_reserved_library`: its contract comes only from vlibc's header, so a program cannot give it `cerastes::ghost` (Audit L's probe e/e01.c)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-annotation_reserved_library` at the marked line (the lemma's line: Audit L's e/e01.c printed it at the macro line, with no stdlib.h)
#include <cerastes.h>

CERASTES_LEMMA(void abort(void) { })  // <- here

int use(int x)
{
  CERASTES_GHOST(abort());
  return x;
}

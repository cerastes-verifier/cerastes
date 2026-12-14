// expect: rejected cerastes-annotation_side_effect @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (the control of `lemma_reject_call_argument_increment.c`): an increment in the argument of a lemma call inside a lemma's body, which step 1 scans today: `annotation_side_effect`
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-annotation_side_effect` at the marked line (`scan_lemma_roots` scans a call argument inside a lemma body, Audit L's attack list says so). UNSURE: the tag (a lemma's parameter is not writable: `n++` may be refused as a write to a parameter first)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void inner(int n) { })

CERASTES_LEMMA(void outer(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  inner(n++);  // <- here
})

int keep(int x)
{
  return x;
}

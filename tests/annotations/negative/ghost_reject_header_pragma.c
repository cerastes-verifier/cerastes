// expect: rejected cerastes-ghost @ tests/annotations/headers/ghost_sys_pragma.h:L5
// expect: rejected cerastes-ghost @ tests/annotations/headers/ghost_sys_pragma.h:L6
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 18 (Audit E, SF1; "nothing outside the program's own code may carry the mark", annotation_checks.cpp `refuse_ghost_code`): a ghost local and a ghost statement in a `#pragma GCC system_header` user header are refused, `ghost`, at the header's lines, today and after Part G (a system header's functions are not verified, so nothing builds them). The sweep (route 1, the IL entry walk) is the only one that reaches a body that `check_body` does not walk: this is the pin of that route's statement half (finding 1 of the audit)
// Pre-registered from Audit E (auditor-report-1.md, SF1; probes audit-e/h03_pragma.c, h04_sys_stmt.c), before any run: two rejections `ghost` at the header's lines 5 and 6. The pragma's own refusal (`system_header_pragma_in_verify`, reported at encode, tests/scalar/negative/reject_header_system_header_pragma.c) is not reported: the sweep runs first and the encoder is not reached when anything was reported (back_end.cpp). UNSURE: if the driver reports the pragma too, a third line at L1 is listed (a hand correction, question 160). No native-ok: negative tests need none (and a `#pragma ... system_header` is a header error in a native-ok test). `--sys_include` (a directory the harness gives the front end) cannot be expressed by a test: `verify-options` is a closed list and vlibc's directory is third_party's
#include <cerastes.h>
#include "../headers/ghost_sys_pragma.h"

int keep(int x)
{
  return x;
}

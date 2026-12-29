// expect: rejected cerastes-verifier_header_name @ tests/vlibc/headers/header_name_probe.h:L3
// mode: c23, c++20
// Pins: record 0083 item 10: the evidence is of one reading of the line: a header without a guard is opened twice and its include of `<cerastes.h>` is live the second time only, which is after the token (the advisor's B5). Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>
#include "../headers/header_name_twice.h"
#include "../headers/header_name_probe.h"
#include "../headers/header_name_set_second.h"
#include "../headers/header_name_twice.h"

int arm(void)
{
  return ARM;
}

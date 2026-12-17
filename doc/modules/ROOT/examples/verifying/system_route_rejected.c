// expect: rejected cerastes-program_file_read_as_system @ L10
// mode: c23, c++20
// A header of the program that the front end reads as a system header is refused, whatever it contains: the front end drops its own warnings in a system header, and the verifier would verify the header as the program's own. Here `<../tests/...>` leaves the system directory that holds cerastes.h and reaches this repository's own file; the quoted include of the same header is the fix (system_route_fixed.c).
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule and before any run; the test-mutator confirms the line on the built binary (question 160).
// tag::source[]
#include <cerastes.h>

// The angle brackets send the name through the system include
// directories; `..` leaves the one that holds cerastes.h and reaches this repository's tests.
#include <../tests/scalar/headers/sysroute_free.h>

int use(int x)
    CERASTES_REQUIRES(x >= 0 && x < 500)
    CERASTES_ENSURES(r, r == x + 2)
{
  return sysroute_inc(sysroute_inc(x));
}
// end::source[]

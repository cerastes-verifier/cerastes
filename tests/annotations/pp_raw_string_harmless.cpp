// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 18, the preprocessor channel (the twin that must NOT be refused; Audit G5's must-pass control): raw string literals with harmless content in unused macros (a raw string object in code is not supported by the verifier: M4.6), next to a ghost local and a `check`. The twin of negative/pp_vaopt_raw_pragma.cpp
// Pre-registered from Audit G5 (auditor-report-8.md, finding 1: "a must-pass control: a raw string with harmless content"), before any run: verifies in c++20 (the rule reads raw-string content only for the names it refuses)
#include <cerastes.h>

// A raw string literal with harmless content (spaces, quotes and a parenthesis, no preprocessor operator) is no channel.
#define DOC R"x(a b "quoted" ) text)x"
#define DOC2 R"(plain)"

int f()
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_CHECK(g == 0);
  return 1;
}

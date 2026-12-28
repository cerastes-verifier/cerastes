// expect: rejected cerastes-ambiguous_source_text @ none
// verify-options: -DSEP=,7, -DKM='"k"SEP'
// twin: tests/scalar/literal_before_macro_name.cpp
// Pins: question 2029, a macro defined on the command line: the value `"k"SEP` is one token for the front end and two for g++ 16. The claim is the front end's own. An error of the command line has no
// position of the program's text
#include <cerastes.h>

#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)

int f() CERASTES_ENSURES(r, r == 3) { return PICK(KM); }

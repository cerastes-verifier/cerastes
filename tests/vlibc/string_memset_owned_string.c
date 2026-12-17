// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 5, 6 and 14: an owned string blanked up to its terminator, `memset(s, ' ', strlen(s))`: the owned string atom is lent as an owned range of `strlen(s)` bytes, the terminator is untouched and no cell below it is zero (`' '` is not 0), so the atom is given back
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: verifies in both modes [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet] UNSURE: whether an `owns_string` atom is lent as the `owns_range` of a byte-range callee is not in item 6's list (it names a read-string callee lent from an owned atom, str_owned_calls_strlen.c); the first run settles it, and a refusal would become a pin with its tag read from the output.
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void blank(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  memset(s, ' ', strlen(s));
}

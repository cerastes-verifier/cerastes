// A verified header of literal_before_macro_name.cpp, with macros of its own (a header means the same in every file): a literal that a line splice separates from a macro's name, apart from the test because scripts/mutate.py lexes no splice outside a directive
#include <cerastes.h>

#define __splice_sep , 7,
#define SPLICE_OTHER(a, b, ...) b
#define SPLICE_PICK(...) SPLICE_OTHER(__VA_ARGS__, 3, 0)

int of_a_splice()
    CERASTES_ENSURES(r, r == 7)
{
  return SPLICE_PICK("k" \
__splice_sep);
}

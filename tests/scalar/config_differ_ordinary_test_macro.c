// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: a `TEST(suite, name)` macro, `suite##_##name`, with <stdlib.h>.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <stdlib.h>

#define TEST(suite, name) static int suite##_##name(void)

TEST(list, empty)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
  return list_empty();  // <- fails
}

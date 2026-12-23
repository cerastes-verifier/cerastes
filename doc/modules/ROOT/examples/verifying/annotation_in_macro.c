// expect: verified
// expect: native-ok
// mode: c23, c++20
// Macros that only copy an annotation: a contract wrapper and a test macro that takes a whole body. Both readings of the program are the same tokens outside the annotations, so the program verifies.
// The repair of annotation_changes_program_rejected.c: nothing in the program may depend on whether an annotation is there.
// tag::source[]
#include <cerastes.h>

// A wrapper for a contract.
#define IN_RANGE(x) CERASTES_REQUIRES(0 <= (x) && (x) <= 100)

// A test macro: the body it takes holds annotations.
#define TEST(name, ...) int name(void) CERASTES_ENSURES(r, r == 0) __VA_ARGS__

int twice(int x)
    IN_RANGE(x)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return x + x;
}

TEST(twice_of_two, {
  int y = twice(2);
  CERASTES_CHECK(y == 4);
  return y - 4;
})
// end::source[]

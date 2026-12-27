// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_stat_struct_reject_bool_array.c`): a `static const` structure with an array member of `bool` is read-only storage
#include <cerastes.h>
#include <stddef.h>

struct flags {
  bool on[2];
};

static const struct flags F = {{true, false}};

int main(void)
{
  return F.on[0];
}

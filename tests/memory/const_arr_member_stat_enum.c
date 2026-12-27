// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_stat_struct_reject_enum_array.c`): a `static const` structure with an array member of an enumeration is read-only storage
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN };

struct flags {
  enum color c[2];
};

static const struct flags F = {{RED, GREEN}};

int main(void)
{
  return F.c[0];
}

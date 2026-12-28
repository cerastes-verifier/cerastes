// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_stat_struct_reject_pointer_array.c`): a `static const` structure with an array member of pointers is read-only storage
#include <cerastes.h>
#include <stddef.h>

static int h;

struct table {
  int *p[2];
};

static const struct table T = {{&h, NULL}};

int main(void)
{
  return T.p[1] == NULL;
}

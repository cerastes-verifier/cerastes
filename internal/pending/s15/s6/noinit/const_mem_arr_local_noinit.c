// expect: verified
// expect: frontend-warning var_with_uninitialized_field @ L16
// expect: native-ok
// c-only: C++ has no default constructor for a `const` member
// Pins: C: an array without an initializer, frozen at its declaration, `count` written element by element
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item a[2];
  a[0].count = 1;
  a[1].count = 2;
  CERASTES_CHECK(a[0].count == 1 && a[1].count == 2);
  return (a[0].count == 1 && a[1].count == 2) ? 0 : 1;
}

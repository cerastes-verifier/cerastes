// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L33
// twin: tests/memory/address_written_forms.c
// Pins: question 2020, record 0084 C1 (a): an address that the front end picked is refused as the initial value of an object of static storage in a function; each verified on `main`
#include <string>
#include <cerastes.h>

static int g;
static int h;
struct S { int* p; int n; };

// the front end picks `&g` (its `std::string` has 24 bytes), the g++ binary holds `&h`
#define PICK ((sizeof(std::string) == 24) ? &g : &h)

int a_static_local()
    CERASTES_ENSURES(r, r == 1)
{
  static int* p = PICK;  // <- here
  return p == &g ? 1 : 2;
}

int a_static_structure()
    CERASTES_ENSURES(r, r == 1)
{
  static const S s = {PICK, 1};  // <- here
  return s.p == &g ? 1 : 2;
}

int* address_arithmetic()
    CERASTES_ENSURES(r, r == &h)
{
  static int* p = (&g + 1 == &h) ? &g : &h;  // <- here
  return p;
}

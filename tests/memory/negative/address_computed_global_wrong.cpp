// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// twin: tests/memory/address_written_forms.c
// Pins: question 2020: a picked address, or one behind a comma, as the initial value of a global, a global structure's member or a global array's element; each verified on `main`
#include <string>
#include <cerastes.h>

static int g;
static int h;
struct S { int* p; int n; };

// the front end picks `&g` (its `std::string` has 24 bytes), the g++ binary holds `&h`
#define PICK ((sizeof(std::string) == 24) ? &g : &h)

static int* P = PICK;  // <- here
static const S K = {PICK, 1};  // <- here
static int* T[2] = {PICK, nullptr};  // <- here
static int* after_a_comma = (static_cast<void>(0), &g);  // <- here

int* a_member_read()
    CERASTES_ENSURES(r, r == &g)
{
  return K.p;
}

int main()
{
  CERASTES_CHECK(P == &g);
  CERASTES_CHECK(T[0] == &g);
  CERASTES_CHECK(after_a_comma == &g);
  return P != &g || T[0] != &g || after_a_comma != &g;
}

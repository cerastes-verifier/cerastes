// expect: verified
// expect: native-ok
// c-only: `struct tm` is read from `<time.h>` as C declares it
// Pins: record 0020, question 1614: `sizeof` of a structure of the C library's headers stays a constant in C, as an initializer, an array element, a bound and a `case` label
#include <cerastes.h>
#include <time.h>

#define OF_TM sizeof(struct tm)

[[maybe_unused]] static const int file_scope[2] = {sizeof(struct tm), OF_TM};

int of_an_initializer(void)
    CERASTES_ENSURES(r, r == 56)
{
  int size = sizeof(struct tm);
  return size;
}

int of_an_element(void)
    CERASTES_ENSURES(r, r == 56)
{
  const int local[1] = {OF_TM};
  CERASTES_CHECK(file_scope[0] == file_scope[1] && local[0] == file_scope[0]);
  return local[0];
}

int of_a_bound(void)
    CERASTES_ENSURES(r, r == 56)
{
  [[maybe_unused]] char room[sizeof(struct tm)];
  return (int)sizeof room;
}

int of_a_case_label(void)
    CERASTES_ENSURES(r, r == 1)
{
  unsigned long k = 56;
  switch (k)
  {
    case sizeof(struct tm):
      return 1;
    default:
      return 0;
  }
}

int main(void)
{
  return of_an_initializer() == of_an_element() && of_a_bound() == 56 && of_a_case_label() == 1 ? 0 : 1;
}

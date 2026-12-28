// expect: verified
// expect: native-ok
// mode: c23, c++20
// A function like `strchr`: a cast removes `const` from a result that points into the string.
#include <cerastes.h>
#include <stddef.h>

// tag::find[]
char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    if (s[i] == c) {
      return (char *)(s + i);
    }
    i++;
  }
  return NULL;
}
// end::find[]

// tag::caller[]
int main()
{
  char name[8] = "key:val";
  char *p = find(name, ':');
  if (p != NULL) {
    *p = '=';
  }
  return 0;
}
// end::caller[]

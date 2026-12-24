// expect: verified
// expect: native-ok
// run-contracts: ok
// `cerastes_strlen` is computed at run time, in both spellings.
#include <cerastes.h>

char first(const char* const s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 0)
    CERASTES_ENSURES(cerastes_string(s))
    CERASTES_ENSURES(r, r == s[0] && r != '\0')
{
    return s[0];
}

char first_cpp(const char* const s)
    CERASTES_REQUIRES(cerastes::string(s) && cerastes::strlen(s) > 0)
    CERASTES_ENSURES(cerastes::string(s))
    CERASTES_ENSURES(r, r == s[0])
{
    return s[0];
}

int main()
{
    char word[4] = "abc";
    return first(word) == 'a' && first_cpp(word) == 'a' ? 0 : 1;
}

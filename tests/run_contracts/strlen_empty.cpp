// expect: error precondition @ L27
// twin: tests/run_contracts/strlen.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: an empty string, so the computed length is 0.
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
    char word[1] = "";
    return first(word) == 'a' ? 0 : 1;
}

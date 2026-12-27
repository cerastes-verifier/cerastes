// expect: verified
// expect: native-ok
// run-contracts: ok
// The range and string atoms of a program's contract, in the C and the C++ spelling, over a valid pointer: under the opt-in an
// atom says "not contradicted", so the program runs through. Each has a twin in atoms/ that passes a null pointer and must be
// stopped. The ownership and liveness atoms are in atoms.cpp (split for the time of one verification, question 1978).
#include <cerastes.h>

int c_owns_range(int* const p, const int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
    return p[n - 1];
}

int cpp_owns_range(int* const p, const int n)
    CERASTES_REQUIRES(n > 0 && cerastes::owns_range(p, n))
    CERASTES_ENSURES(cerastes::owns_range(p, n))
{
    return p[n - 1];
}

int c_reads_range(const int* const p, const int n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
    return p[n - 1];
}

int cpp_reads_range(const int* const p, const int n)
    CERASTES_REQUIRES(n > 0 && cerastes::reads_range(p, n))
    CERASTES_ENSURES(cerastes::reads_range(p, n))
{
    return p[n - 1];
}

int c_string(const char* const s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
    return s[0];
}

int cpp_string(const char* const s)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(cerastes::string(s))
{
    return s[0];
}

int c_owns_string(char* const s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
    return s[0];
}

int cpp_owns_string(char* const s)
    CERASTES_REQUIRES(cerastes::owns_string(s))
    CERASTES_ENSURES(cerastes::owns_string(s))
{
    return s[0];
}

int main()
{
    int cells[3] = {1, 2, 3};
    char word[4] = "abc";
    const int range = c_owns_range(cells, 3);
    const int range_cpp = cpp_owns_range(cells, 3);
    const int some = c_reads_range(cells, 3);
    const int some_cpp = cpp_reads_range(cells, 3);
    const int text = c_string(word);
    const int text_cpp = cpp_string(word);
    const int owned_text = c_owns_string(word);
    const int owned_text_cpp = cpp_owns_string(word);
    const bool all = range == 3 && range_cpp == 3 && some == 3 && some_cpp == 3 && text == 'a' && text_cpp == 'a' &&
                     owned_text == 'a' && owned_text_cpp == 'a';
    return all ? 0 : 1;
}

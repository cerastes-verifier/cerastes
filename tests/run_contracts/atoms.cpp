// expect: verified
// expect: native-ok
// run-contracts: ok
// Every atom of a program's contract, in the C and the C++ spelling, over a valid pointer: under the opt-in an atom says "not
// contradicted", so the program runs through. Each has a twin in atoms/ that passes a null pointer and must be stopped.
#include <cerastes.h>
#include <stdlib.h>

int c_owns(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
    return *p;
}

int cpp_owns(int* const p)
    CERASTES_REQUIRES(cerastes::owns(*p))
    CERASTES_ENSURES(cerastes::owns(*p))
{
    return *p;
}

int c_reads(const int* const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
    return *p;
}

int cpp_reads(const int* const p)
    CERASTES_REQUIRES(cerastes::reads(*p))
    CERASTES_ENSURES(cerastes::reads(*p))
{
    return *p;
}

int c_live(const int* p)
    CERASTES_REQUIRES(cerastes_live(p))
{
    return p != nullptr ? 1 : 0;
}

int cpp_live(const int* p)
    CERASTES_REQUIRES(cerastes::live(p))
{
    return p != nullptr ? 1 : 0;
}

void c_owns_block(int* p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
    free(p);
}

void cpp_owns_block(int* p)
    CERASTES_REQUIRES(cerastes::owns_block(p))
{
    free(p);
}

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

// a global: the address of a local passed to these calls may not be given back before the local ends
int x = 1;

int main()
{
    int cells[3] = {1, 2, 3};
    char word[4] = "abc";
    const int owned = c_owns(&x);
    const int owned_cpp = cpp_owns(&x);
    const int read = c_reads(&x);
    const int read_cpp = cpp_reads(&x);
    const int live = c_live(&x);
    const int live_cpp = cpp_live(&x);
    const int range = c_owns_range(cells, 3);
    const int range_cpp = cpp_owns_range(cells, 3);
    const int some = c_reads_range(cells, 3);
    const int some_cpp = cpp_reads_range(cells, 3);
    const int text = c_string(word);
    const int text_cpp = cpp_string(word);
    const int owned_text = c_owns_string(word);
    const int owned_text_cpp = cpp_owns_string(word);
    int* first = static_cast<int*>(calloc(1, sizeof(int)));
    if (first != nullptr) {
        c_owns_block(first);
    }
    int* second = static_cast<int*>(calloc(1, sizeof(int)));
    if (second != nullptr) {
        cpp_owns_block(second);
    }
    const bool all = owned == 1 && owned_cpp == 1 && read == 1 && read_cpp == 1 && live == 1 && live_cpp == 1 && range == 3 &&
                     range_cpp == 3 && some == 3 && some_cpp == 3 && text == 'a' && text_cpp == 'a' && owned_text == 'a' &&
                     owned_text_cpp == 'a';
    return all ? 0 : 1;
}

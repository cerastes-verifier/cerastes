// expect: verified
// expect: native-ok
// run-contracts: ok
// The ownership and liveness atoms of a program's contract, in the C and the C++ spelling, over a valid pointer: under the
// opt-in an atom says "not contradicted", so the program runs through. Each has a twin in atoms/ that passes a null pointer and
// must be stopped. The range and string atoms are in atoms_ranges.cpp (split for the time of one verification, question 1978).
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

// a global: the address of a local passed to these calls may not be given back before the local ends
int x = 1;

int main()
{
    const int owned = c_owns(&x);
    const int owned_cpp = cpp_owns(&x);
    const int read = c_reads(&x);
    const int read_cpp = cpp_reads(&x);
    const int live = c_live(&x);
    const int live_cpp = cpp_live(&x);
    int* first = static_cast<int*>(calloc(1, sizeof(int)));
    if (first != nullptr) {
        c_owns_block(first);
    }
    int* second = static_cast<int*>(calloc(1, sizeof(int)));
    if (second != nullptr) {
        cpp_owns_block(second);
    }
    const bool all = owned == 1 && owned_cpp == 1 && read == 1 && read_cpp == 1 && live == 1 && live_cpp == 1;
    return all ? 0 : 1;
}

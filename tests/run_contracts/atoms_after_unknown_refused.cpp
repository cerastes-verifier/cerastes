// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L46
// expect: rejected cerastes-unsupported_annotation @ L55
// expect: rejected cerastes-string @ L64
// expect: rejected cerastes-unsupported_annotation @ L64
// expect: rejected cerastes-string @ L73
// expect: rejected cerastes-unsupported_annotation @ L73
// expect: rejected cerastes-string @ L82
// expect: rejected cerastes-unsupported_annotation @ L82
// expect: rejected cerastes-string @ L91
// expect: rejected cerastes-unsupported_annotation @ L91
// run-contracts: ok
// atoms_after_unknown.cpp for the range and string atoms, which `cerastes verify` refuses behind an unknown (a guard that reads
// memory): under the opt-in they are false after the mark like the others, so `count` is not called.
#include <cerastes.h>

CERASTES_PURE int count(const int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0)
    CERASTES_DECREASES(n)
{
    return n == 0 ? 0 : count(n - 1);
}

void c_owns_range(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns_range(q, 1) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_owns_range(q, 1) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_owns_range(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::owns_range(q, 1) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::owns_range(q, 1) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void c_reads_range(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads_range(q, 1) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_reads_range(q, 1) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_reads_range(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::reads_range(q, 1) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::reads_range(q, 1) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void c_string(const int* const p, char* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_string(q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_string(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_string(const int* const p, char* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::string(q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::string(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void c_owns_string(const int* const p, char* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns_string(q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_owns_string(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_owns_string(const int* const p, char* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::owns_string(q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::owns_string(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

int main()
{
    const int p = 0;
    int number = 0;
    char word[4] = "abc";
    c_owns_range(&p, &number, -1);
    cpp_owns_range(&p, &number, -1);
    c_reads_range(&p, &number, -1);
    cpp_reads_range(&p, &number, -1);
    c_string(&p, word, -1);
    cpp_string(&p, word, -1);
    c_owns_string(&p, word, -1);
    cpp_owns_string(&p, word, -1);
    return p;
}

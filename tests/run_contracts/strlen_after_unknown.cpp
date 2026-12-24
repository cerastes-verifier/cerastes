// expect: verified
// expect: native-ok
// run-contracts: ok
// `cerastes_strlen` still counts after the mark (record 0008, "Amended by S17", item 5), in both spellings: a length of 0 would
// be a made-up value on a path that the program is on, and these clauses divide by it.
#include <cerastes.h>

void c_length(const char* const s, int* const p)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 0 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns(*p) && *p == cerastes_old(*p) && 100 / cerastes_strlen(s) <= 100)
{
    (void)s;
    (void)p;
}

void cpp_length(const char* const s, int* const p)
    CERASTES_REQUIRES(cerastes::string(s) && cerastes::strlen(s) > 0 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes::string(s) && cerastes_owns(*p) && *p == cerastes_old(*p) && 100 / cerastes::strlen(s) <= 100)
{
    (void)s;
    (void)p;
}

int main()
{
    char word[4] = "abc";
    int x = 1;
    c_length(word, &x);
    cpp_length(word, &x);
    return 0;
}

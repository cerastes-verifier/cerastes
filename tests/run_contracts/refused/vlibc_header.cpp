// expect: verified
// expect: native-ok
// run-contracts: 1 refused declaration adds contracts @ none
// run-contracts: 2 refused declaration adds contracts @ none
// vlibc's headers put contracts on a later declaration: they do not build with the opt-in yet.
#include <cerastes.h>

#include <vlibc/stdlib.h>

int main()
{
    return 0;
}

// expect: verified
// expect: native-ok
// run-contracts-flags: -std=c++20
// run-contracts: 1 refused needs a C++26 compiler with contracts @ none
// run-contracts: 2 refused needs a C++26 compiler with contracts @ none
// The opt-in without contracts: an `#error`, not a program that checks nothing.
#include <cerastes.h>

int main()
{
    return 0;
}

// expect: rejected cerastes-unsupported_declaration @ L7
// run-contracts: 1 refused contracts cannot be added to virtual functions @ L8
// run-contracts: 2 refused contracts cannot be added to virtual functions @ L8
// C++26 has no contracts on virtual functions yet.
#include <cerastes.h>

struct shape {
    virtual int sides(const int n)
        CERASTES_REQUIRES(n >= 0)
    {
        return n;
    }
};

int main()
{
    return 0;
}

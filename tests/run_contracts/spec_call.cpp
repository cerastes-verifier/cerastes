// expect: rejected cerastes-spec_call_in_code @ L13
// expect: rejected cerastes-spec_call_in_code @ L14
// expect: rejected cerastes-spec_call_in_code @ L15
// run-contracts: ok
// `cerastes verify` refuses a call of a specification function in code; under the opt-in it links and answers, and it neither sets
// nor sees the mark: the atom after the sequence is true.
#include <cerastes.h>

int main()
{
    int x = 0;
    // not `const`: g++ would evaluate such an initializer as a constant, where nothing sets a mark
    auto n = cerastes::seq<int>(1, 2).size();
    bool owned = cerastes::owns(x);
    return n == 0 && owned && cerastes_live(&x) ? 0 : 1;
}

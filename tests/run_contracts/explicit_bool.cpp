// expect: rejected cerastes-unsupported_declaration @ L8
// expect: rejected cerastes-unsupported_expression @ L19
// run-contracts: ok
// A clause is converted to `bool` explicitly (record 0008, "Amended by S17", item 3), so a condition with an explicit
// conversion builds under the opt-in.  For the run only: `cerastes verify` refuses the member function.
#include <cerastes.h>

struct flag {
    bool on;
    explicit operator bool() const
    {
        return on;
    }
};

int main()
{
    const flag f {true};
    CERASTES_CHECK(f);
    return 0;
}

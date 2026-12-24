// GCC 16.0.1 and 16.1.0: g++ -std=c++26 -fcontracts -fcontracts-client-check=pre -DK=1 (or 2) -c: internal compiler error in gimple_add_tmp_var, gimplify.cc:841.
// A call, checked in the caller, of a function that the same file also defines, whose contract has a temporary with a destructor. A function defined elsewhere is fine, and so is the file without
// -fcontracts-client-check. Not filed (S17, 2026-12-24).
struct c { c() {} ~c() {} bool operator()(bool b) const { return b; } };
#if K == 1
int half(int x) pre(c{}(x >= 0));
int half(int x) { return x / 2; }
int v = half(2);
#elif K == 2
int half(int x) pre(c{}(x >= 0)) { return x / 2; }
int main() { return half(half(4)); }
#endif

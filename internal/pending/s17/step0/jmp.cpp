// can the evaluation of a clause be left at the first unknown?
#include <cstdio>
#include <cstdlib>
#if K == 1
int f(int n) pre(({ bool b_; try { b_ = n > 0; } catch (int) { b_ = true; } b_; })) { return n; }
#elif K == 2
int f(int n) { contract_assert(({ bool b_; try { b_ = n > 0; } catch (int) { b_ = true; } b_; })); return n; }
#elif K >= 3
inline constinit thread_local void* buf_[5];
[[gnu::noinline]] inline bool out_() { __builtin_longjmp(buf_, 1); }
int f(int n) pre(__builtin_setjmp(const_cast<void**>(buf_)) || (n > 0 && out_() && 10 / (n - 1) > 0));
int f(int n) { return n; }
int g(int n) 
{
    int s = 0; volatile int vz = n; const int z = vz;
    for (int i = 0; i < n; ++i)
    {
        contract_assert(__builtin_setjmp(const_cast<void**>(buf_)) || (i >= 0 && out_() && 10 / (n - z) > 0));
        s += i;
        contract_assert(__builtin_setjmp(const_cast<void**>(buf_)) || (s >= 0 && out_() && 10 / (n - z) > 0));
    }
    return s;
}
#endif
int main(int argc, char**)
{
#if K >= 3
    std::printf("%d\n", g(argc + 4));
#endif
    std::printf("%d\n", f(argc));
}
